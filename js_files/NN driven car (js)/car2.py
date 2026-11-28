import sys
import math
from PyQt6.QtWidgets import QApplication, QGraphicsView, QGraphicsScene
from PyQt6.QtCore import Qt, QTimer, QPointF
from PyQt6.QtGui import QPen, QBrush, QColor, QPolygonF, QPainter

def lerp(a,b,t):
    return a + (b-a)*t
def get_intersection(A,B,C,D):
    t_top = (D.x()-C.x())*(A.y()-C.y()) - (D.y()-C.y())*(A.x()-C.x())
    u_top = (C.y()-A.y())*(A.x()-B.x()) - (C.x()-A.x())*(A.y()-B.y())
    bottom = (D.y()-C.y())*(B.x()-A.x()) - (D.X()-C.x())*(B.y()-A.y())
    if bottom != 0:
        t = t_top/bottom
        u = u_top/bottom
        if 0<=t<=1 and 0<=u<=1:
            return QPointF(
                lerp(A.x(), B.x(), t), 
                lerp(A.y(), B.y(), t)
            ), t
    return None, None

class Controls:
    def __init__(self):
        self.forward = False
        self.reverse = False
        self.left = False
        self.right = False

class Road:
    def __init__(self, center_x, width, lane_count=3):
        self.center_x = center_x
        self.width = width
        self.lane_count = lane_count
        self.left = center_x - width/2
        self.right = center_x - width/2
        self.top = -1000000
        self.bottom = 1000000
        self.borders = [
            (QPointF(self.left, self.top), QPointF(self.left, self.bottom)), 
            (QPointF(self.right, self.top), QPointF(self.right, self.bottom)), 
        ]
    def lane_center(self, i):
        lane_width = self.width / self.lane_count
        return self.left + lane_width/2 + min(i, self.lane_count - 1)*lane_width
    def draw(self, scene):
        border_pen = QPen(Qt.GlobalColor.black)
        border_pen.setWidth(5)
        border_pen.setCosmetic(True)
        lane_pen = QPen(Qt.GlobalColor.black)
        lane_pen.setWidth(3)
        lane_pen.setStyle(Qt.PenStyle.DashLine)
        lane_pen.setDashPattern([30,30])
        lane_pen.setCapStyle(Qt.PenCapStyle.FlatCap)
        lane_pen.setCosmetic(True)
        for i in range(1, self.lane_count):
            x = self.left + (self.width / self.lane_count)*i
            scene.addLine(x, self.top, x, self.bottom, lane_pen)
        for a, b in self.borders:
            scene.addLine(a.x(), a.y(), b.x(), b.y(), border_pen)

class Car:
    def __init__(self, x, y):
        self.x = x
        self.y = y
        self.width = 30
        self.height = 50
        self.speed = 0
        self.max_speed = 4
        self.acc = 0.1
        self.friction = 0.05
        self.angle = 0
        self.controls = Controls()
    def update(self):
        if self.controls.forward:
            self.speed += self.acc
        if self.controls.reverse:
            self.speed -= self.acc
        self.speed = max(-self.max_speed/2, min(self.speed, self.max_speed))#clamps speed
        if self.speed > 0:
            self.speed -= self.friction
        elif self.speed < 0:
            self.speed += self.friction
        if abs(self.speed) <self.friction:
            self.speed = 0
        if self.speed != 0:
            flip = 1 if self.speed > 0 else -1
            if self.controls.left:
                self.angle += 0.03*flip
            if self.controls.right:
                self.angle -= 0.03*flip
        self.x -= math.sin(self.angle)*self.speed
        self.y -= math.cos(self.angle)*self.speed
    def polygon(self):
        r = math.hypot(self.width, self.height) / 2
        alpha = math.atan2(self.width, self.height)
        points = [QPointF(self.x - math.sin(self.angle - alpha)*r, self.y - math.cos(self.angle - alpha)*r), 
                  QPointF(self.x - math.sin(self.angle + alpha)*r, self.y - math.cos(self.angle + alpha)*r),
                  QPointF(self.x - math.sin(math.pi + self.angle - alpha)*r, self.y - math.cos(math.pi + self.angle - alpha)*r),
                  QPointF(self.x - math.sin(math.pi + self.angle + alpha)*r, self.y - math.cos(math.pi + self.angle + alpha)*r)]
        return QPolygonF(points)

class World(QGraphicsView):
    def __init__(self):
        super().__init__()###
        self.scene = QGraphicsScene()
        self.scene.setSceneRect(0,-1000000,300,2000000)
        self.setScene(self.scene)
        self.setRenderHint(QPainter.RenderHint.Antialiasing)
        self.setBackgroundBrush(QColor(230,230,230))
        self.road = Road(150,270)
        self.car = Car(150,400)
        self.timer = QTimer()
        self.timer.timeout.connect(self.update_world)
        self.timer.start(16)
    def update_world(self):
        self.car.update()
        self.scene.clear()
        self.road.draw(self.scene)
        poly = self.car.polygon()
        self.scene.addPolygon(
            poly,
            QPen(Qt.GlobalColor.black),
            QBrush(Qt.GlobalColor.blue)
        )
        self.centerOn(self.car.x, self.car.y)
    def keyPressEvent(self,e):
        if e.key() == Qt.Key.Key_Up:
            self.car.controls.forward = True
        if e.key() == Qt.Key.Key_Down:
            self.car.controls.reverse = True
        if e.key() == Qt.Key.Key_Left:
            self.car.controls.left = True
        if e.key() == Qt.Key.Key_Right:
            self.car.controls.right = True
    def keyReleaseEvent(self,e):
        if e.key() == Qt.Key.Key_Up:
            self.car.controls.forward = False
        if e.key() == Qt.Key.Key_Down:
            self.car.controls.reverse = False
        if e.key() == Qt.Key.Key_Right:
            self.car.controls.right = False
        if e.key() == Qt.Key.Key_Left:
            self.car.controls.left = False

app = QApplication(sys.argv)
w = World()
w.resize(300,600)
w.show()
sys.exit(app.exec())
        
