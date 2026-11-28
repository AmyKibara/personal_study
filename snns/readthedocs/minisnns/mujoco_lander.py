"""
MuJoCo version of the bee-landing world.

Replaces two things from the notebook:
  * render()      -> MuJoCo renders a real downward-looking camera over a textured floor
  * the physics   -> MuJoCo simulates a 1-DoF lander (z thrust + gravity + real ground contact)

Everything else (EventCamera, DivergenceSNN, controller) is unchanged.

Only dependencies: mujoco, numpy.
"""
import os
import platform
import struct
import zlib

# On a headless Linux box (Colab, server) MuJoCo needs an offscreen OpenGL backend.
# Must be set BEFORE `import mujoco`. Laptops with a display don't need this.
if platform.system() == "Linux" and "MUJOCO_GL" not in os.environ and not os.environ.get("DISPLAY"):
    os.environ["MUJOCO_GL"] = "egl"

import numpy as np
import mujoco

# ---- constants (same names/values as the notebook's config cell) ----
IMG = 32                 # event-camera resolution
SUB = 3                  # render at IMG*SUB, average down (anti-aliasing)
RENDER_RES = IMG * SUB
FPS = 20                 # control + camera rate
DT = 1.0 / FPS
TEX_WORLD = 4.0          # one texture tile covers 4 m x 4 m
G = 9.81
U_MAX = 2.0 * G          # max thrust acceleration (m/s^2)
H_TOUCH = 0.15           # camera height at which the feet touch the ground
MASS = 1.0               # kg (thrust force = MASS * u, so u stays an acceleration like in the notebook)
SIM_DT = 0.002           # MuJoCo physics step; 25 substeps per 50 ms control step


def _png_rgb(img_u8):
    """Minimal PNG encoder (RGB, 8-bit) so we can hand MuJoCo a texture from memory, no PIL needed."""
    h, w, _ = img_u8.shape
    raw = b"".join(b"\x00" + img_u8[y].tobytes() for y in range(h))   # filter byte 0 per row

    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    return (b"\x89PNG\r\n\x1a\n"
            + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 6))
            + chunk(b"IEND", b""))


def _mirrored_tile_png(gray01):
    """Gray [0,1] image -> periodic mirrored tile (PNG bytes), same as the notebook's reflection padding.

    The 2x2 mirrored block has period 2*TEX_WORLD = 8 m. We roll it by half a cell so the ORIGINAL texture
    sits centred on the plane's centre (world x=y=0), exactly like the notebook where the texture spans
    [-2, 2] m and is mirrored beyond that.
    """
    g = np.asarray(gray01, dtype=np.float32)
    block = np.block([[g, g[:, ::-1]], [g[::-1], g[::-1, ::-1]]])
    block = np.roll(block, shift=(g.shape[0] // 2, g.shape[1] // 2), axis=(0, 1))
    u8 = np.clip(block * 255.0 + 0.5, 0, 255).astype(np.uint8)
    return _png_rgb(np.repeat(u8[..., None], 3, axis=2))


def build_xml(plane_half=20.0):
    """MJCF (MuJoCo's XML model format). Periodic mirrored tile is 2*TEX_WORLD = 8 m; plane is 40 m wide (5 tiles)."""
    repeat = int(round(2 * plane_half / (2 * TEX_WORLD)))                # tiles across the plane
    return f"""
<mujoco model="bee_lander">
  <option timestep="{SIM_DT}" gravity="0 0 -{G}"/>
  <visual>
    <!-- no headlight: the floor is self-lit (emission), so brightness does not depend on height -->
    <headlight ambient="0 0 0" diffuse="0 0 0" specular="0 0 0"/>
    <global offwidth="640" offheight="480"/>
    <quality offsamples="4"/>
  </visual>
  <asset>
    <texture name="sky" type="skybox" builtin="gradient" rgb1="0.55 0.7 0.9" rgb2="0.1 0.12 0.2" width="64" height="64"/>
    <texture name="ground_tex" type="2d" file="ground.png"/>
    <material name="ground_mat" texture="ground_tex" texrepeat="{repeat} {repeat}"
              emission="1" specular="0" shininess="0" reflectance="0"/>
    <material name="body_mat" rgba="0.95 0.5 0.1 1" emission="0.8"/>
  </asset>
  <worldbody>
    <geom name="floor" type="plane" size="{plane_half} {plane_half} 0.1" material="ground_mat"
          contype="1" conaffinity="1"/>
    <body name="lander" pos="0 0 0">
      <!-- three slide joints = a point mass that can only translate (no tilting) -->
      <joint name="x" type="slide" axis="1 0 0"/>
      <joint name="y" type="slide" axis="0 1 0"/>
      <joint name="z" type="slide" axis="0 0 1"/>
      <inertial pos="0 0 0" mass="{MASS}" diaginertia="0.01 0.01 0.01"/>
      <!-- body box: top face at the camera, bottom face {H_TOUCH} m below it (= touchdown height).
           group=1 so the downward camera can hide it; collisions still work. -->
      <geom name="chassis" type="box" pos="0 0 -{H_TOUCH/2}" size="0.12 0.12 {H_TOUCH/2}"
            material="body_mat" group="1" contype="1" conaffinity="1"/>
      <geom name="beacon" type="sphere" pos="0 0 0.25" size="0.25" rgba="1 0.15 0.1 1" material="body_mat"
            group="1" contype="0" conaffinity="0" mass="0"/>   <!-- visual only, makes the lander easy to see -->
      <camera name="down" pos="0 0 0" fovy="90"/>      <!-- identity orientation: looks along -z = straight down -->
    </body>
    <camera name="side" pos="11 -11 6" xyaxes="1 1 0 0 0 1" fovy="60"/>   <!-- fixed third-person view of the descent -->
  </worldbody>
  <actuator>
    <!-- thrust: force on the z joint, 0..MASS*U_MAX newtons. ctrl = MASS * u -->
    <motor name="thrust" joint="z" gear="1" ctrllimited="true" ctrlrange="0 {MASS * U_MAX}"/>
  </actuator>
</mujoco>
"""


class MuJoCoLander:
    """1-DoF lander with a downward camera.

    env = MuJoCoLander(texture_gray01)         # texture: 2-D numpy array in [0,1]
    frame = env.reset(h0=8.0, v0=1.0, lat_speed=0.3)   # IMG x IMG float32 frame in [0,1]
    frame = env.step(u)                        # u = thrust acceleration (m/s^2), held for DT seconds
    env.h, env.v                               # height (m), DOWNWARD speed (m/s), like the notebook
    env.touched, env.touch_speed               # contact flag, downward speed just before impact
    """

    def __init__(self, texture_gray01, plane_half=20.0):
        self.plane_half = plane_half
        self._renderer = None
        self.set_texture(texture_gray01)

    # ---------- model / texture ----------
    def set_texture(self, texture_gray01):
        """(Re)build the model with a new ground texture. Takes a few ms."""
        tex = np.asarray(texture_gray01, dtype=np.float32)
        tex = tex.squeeze()
        assets = {"ground.png": _mirrored_tile_png(tex)}
        self.model = mujoco.MjModel.from_xml_string(build_xml(self.plane_half), assets)
        self.data = mujoco.MjData(self.model)
        self.n_sub = int(round(DT / self.model.opt.timestep))
        self._jx = self.model.joint("x").qposadr[0]
        self._jy = self.model.joint("y").qposadr[0]
        self._jz = self.model.joint("z").qposadr[0]
        self._vx = self.model.joint("x").dofadr[0]
        self._vz = self.model.joint("z").dofadr[0]
        self._floor = self.model.geom("floor").id
        if self._renderer is not None:
            self._renderer.close()
        self._renderer = mujoco.Renderer(self.model, RENDER_RES, RENDER_RES)
        self._side = mujoco.Renderer(self.model, 360, 480)
        self._opt_down = mujoco.MjvOption()
        self._opt_down.geomgroup[1] = 0            # hide the lander body from its own camera
        self._opt_side = mujoco.MjvOption()

    # ---------- state ----------
    @property
    def h(self):
        return float(self.data.qpos[self._jz])

    @property
    def v(self):                                    # downward speed, positive = descending
        return float(-self.data.qvel[self._vz])

    def reset(self, h0=8.0, v0=1.0, lat_speed=0.3):
        mujoco.mj_resetData(self.model, self.data)
        self.data.qpos[self._jx] = 0.0
        self.data.qpos[self._jy] = 0.0
        self.data.qpos[self._jz] = h0
        self.data.qvel[self._vz] = -v0              # MuJoCo z is up, so descending = negative
        self.data.qvel[self._vx] = lat_speed        # constant drift (no friction/damping, so it persists)
        self.data.ctrl[:] = 0.0
        self.touched = False
        self.touch_speed = None
        mujoco.mj_forward(self.model, self.data)
        return self.render_down()

    # ---------- stepping ----------
    def step(self, u):
        """Apply thrust acceleration u for one control period (zero-order hold), return new camera frame."""
        self.data.ctrl[0] = MASS * float(np.clip(u, 0.0, U_MAX))
        for _ in range(self.n_sub):
            v_before = self.v
            mujoco.mj_step(self.model, self.data)
            if not self.touched and self._in_contact():
                self.touched = True
                self.touch_speed = v_before         # speed just before the feet hit
                break
        return self.render_down()

    def _in_contact(self):
        d = self.data
        for i in range(d.ncon):
            c = d.contact[i]
            if c.geom1 == self._floor or c.geom2 == self._floor:
                return True
        return False

    # ---------- cameras ----------
    def render_down(self):
        """IMG x IMG grayscale frame in [0,1] from the downward camera (rendered at 3x, box-averaged)."""
        self._renderer.update_scene(self.data, camera="down", scene_option=self._opt_down)
        rgb = self._renderer.render().astype(np.float32) / 255.0                  # [R,R,3]
        gray = rgb @ np.array([0.299, 0.587, 0.114], dtype=np.float32)            # luminance
        return gray.reshape(IMG, SUB, IMG, SUB).mean(axis=(1, 3))                 # SUBxSUB average pool

    def render_side(self):
        """RGB uint8 third-person view, for pictures/videos of the landing."""
        self._side.update_scene(self.data, camera="side", scene_option=self._opt_side)
        return self._side.render().copy()

    def close(self):
        for r in (self._renderer, self._side):
            if r is not None:
                r.close()
        self._renderer = self._side = None
