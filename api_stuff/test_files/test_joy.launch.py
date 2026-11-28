"""
Standalone joystick test. No auracle packages needed.

    ros2 launch ./test_joy.launch.py source:=udp    # WSL: Windows bridge feeds /joy
    ros2 launch ./test_joy.launch.py source:=joy    # native Linux / Pi: real joy_node
    ros2 launch ./test_joy.launch.py source:=none   # no controller: feed /joy by hand

Starts teleop_twist_joy with ../joystick.yaml and prints /cmd_vel_joy to the terminal.
"""
import os

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node

HERE = os.path.dirname(os.path.abspath(__file__))


def generate_launch_description():
    source = LaunchConfiguration('source')
    joy_params = os.path.join(HERE, 'joystick.yaml')

    def is_source(name):
        return IfCondition(PythonExpression(["'", source, "' == '", name, "'"]))

    joy_node = Node(
        package='joy',
        executable='joy_node',
        name='joy_node',
        parameters=[joy_params],
        condition=is_source('joy'),
    )

    udp_node = ExecuteProcess(
        cmd=['python3', os.path.join(HERE, 'joy_udp_node.py')],
        output='screen',
        condition=is_source('udp'),
    )

    teleop_node = Node(
        package='teleop_twist_joy',
        executable='teleop_node',
        name='teleop_twist_joy_node',
        parameters=[joy_params],
        remappings=[('cmd_vel', 'cmd_vel_joy')],
    )

    # The "something prints in my terminal" part.
    echo = ExecuteProcess(
        cmd=['ros2', 'topic', 'echo', '--no-daemon', '/cmd_vel_joy'],
        output='screen',
    )

    return LaunchDescription([
        DeclareLaunchArgument('source', default_value='joy',
                              description='udp | joy | none'),
        joy_node,
        udp_node,
        teleop_node,
        echo,
    ])