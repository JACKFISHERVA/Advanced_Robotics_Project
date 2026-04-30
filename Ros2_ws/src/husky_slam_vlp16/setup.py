from setuptools import setup

package_name = 'husky_slam_vlp16'

setup(
    name=package_name,
    version='0.0.1',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
        ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/launch', ['launch/slam.launch.py']),
        ('share/' + package_name + '/config', ['config/slam.yaml']),
        ('share/' + package_name + '/rviz', ['rviz/slam.rviz']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='user',
    maintainer_email='user@todo.com',
    description='Husky SLAM Toolbox + VLP16 pipeline',
    license='MIT',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'imu_corrector = husky_slam_vlp16.imu_frame_corrector:main',
            'robust_imu_plane_vlp16_scan = husky_slam_vlp16.robust_imu_plane_vlp16_scan:main',
        ],
    },
)
