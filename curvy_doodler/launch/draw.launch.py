from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():

    return LaunchDescription(
        [
            Node(
                package="curvy_doodler",
                executable="draw_node",
                name="draw_node",
                output="screen",
            ),
            Node(
                package="rviz2",
                executable="rviz2",
                name="draw_rviz",
                output="screen",
            ),
        ]
    )
