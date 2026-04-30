import os

from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    pkg_dir = get_package_share_directory('husky_slam_vlp16')

    slam_config = os.path.join(pkg_dir, 'config', 'slam.yaml')
    rviz_config = os.path.join(pkg_dir, 'rviz', 'slam.rviz')

    slam = Node(
        package='slam_toolbox',
        executable='async_slam_toolbox_node',
        name='slam_toolbox',
        output='screen',
        parameters=[slam_config],
        remappings=[
            ('/tf', '/a200_0252/tf'),
            ('/tf_static', '/a200_0252/tf_static'),
            ('/map', '/a200_0252/map'),
        ],
    )

    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
        arguments=['-d', rviz_config],
        remappings=[
            ('/tf', '/a200_0252/tf'),
            ('/tf_static', '/a200_0252/tf_static'),
        ],
    )
    terrain_mapper = Node(
        package='husky_slam_vlp16',
        executable='terrain_mapper',
        name='terrain_mapper',
        output='screen',
        parameters=[{
            'lidar_cloud_topic': '/a200_0252/sensors/lidar3d_0/points',
            'depth_cloud_topic': '/a200_0252/sensors/camera_0/points',
            'imu_topic': '/a200_0252/sensors/imu_0/data',
            'map_frame': 'map',
            'grid_size_m': 20.0,
            'resolution': 0.10,
            'min_z': -1.0,
            'max_z': 2.0,
            'max_safe_slope_deg': 12.0,
            'max_danger_slope_deg': 25.0,
            'lidar_weight': 0.7,
            'depth_weight': 1.0,
            'use_imu_compensation': True,
    }]
)
    IMU_Correction = Node(
            package='husky_slam_vlp16',   # ← replace this
            executable='imu_corrector',  # ← name from setup.py entry_points
            name='imu_corrector',
            output='screen',
            # Optional: remap topics instead of hardcoding
            remappings=[
                ('/a200_0252/sensors/imu_0/data', '/a200_0252/sensors/imu_0/data'),
                ('/a200_0252/sensors/imu_0/data_corrected', '/a200_0252/sensors/imu_0/data_corrected'),
            ],

            parameters=[
                # If you later want to parametrize rotation, put them here
            ]
        )

    return LaunchDescription([
        slam,
        rviz,
        IMU_Correction

        #terrain_mapper
    ])
