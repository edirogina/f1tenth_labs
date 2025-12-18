from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():

    talker_node = Node(
        package='lab1_pkg',
        executable='talker',
        name='talker',
        parameters=[
            {'v': 1.0},
            {'d': 0.2}
        ]
    )

    relay_node = Node(
        package='lab1_pkg',
        executable='relay',
        name='relay'
    )

    return LaunchDescription([
        talker_node,
        relay_node
    ])
