#!/usr/bin/env python3

import math
import numpy as np

import rclpy
from rclpy.node import Node

from sensor_msgs.msg import PointCloud2, Imu
from nav_msgs.msg import OccupancyGrid
from std_msgs.msg import Float32
import sensor_msgs_py.point_cloud2 as pc2


class TerrainMapper(Node):
    def __init__(self):
        super().__init__('terrain_mapper')

        # Topics
        self.declare_parameter('lidar_cloud_topic', '/a200_0252/sensors/lidar3d_0/points')
        self.declare_parameter('depth_cloud_topic', '/a200_0252/sensors/camera_0/points')
        self.declare_parameter('imu_topic', '/a200_0252/sensors/imu_0/data')

        # Map params
        self.declare_parameter('map_frame', 'map')
        self.declare_parameter('grid_size_m', 20.0)
        self.declare_parameter('resolution', 0.10)

        # Height limits
        self.declare_parameter('min_z', -1.0)
        self.declare_parameter('max_z', 2.0)

        # Slope thresholds
        self.declare_parameter('max_safe_slope_deg', 12.0)
        self.declare_parameter('max_danger_slope_deg', 25.0)

        # Sensor weights
        self.declare_parameter('lidar_weight', 0.7)
        self.declare_parameter('depth_weight', 1.0)

        # Use IMU pitch/roll compensation
        self.declare_parameter('use_imu_compensation', True)

        self.lidar_cloud_topic = self.get_parameter('lidar_cloud_topic').value
        self.depth_cloud_topic = self.get_parameter('depth_cloud_topic').value
        self.imu_topic = self.get_parameter('imu_topic').value

        self.map_frame = self.get_parameter('map_frame').value
        self.grid_size_m = float(self.get_parameter('grid_size_m').value)
        self.resolution = float(self.get_parameter('resolution').value)

        self.min_z = float(self.get_parameter('min_z').value)
        self.max_z = float(self.get_parameter('max_z').value)

        self.max_safe_slope_deg = float(self.get_parameter('max_safe_slope_deg').value)
        self.max_danger_slope_deg = float(self.get_parameter('max_danger_slope_deg').value)

        self.lidar_weight = float(self.get_parameter('lidar_weight').value)
        self.depth_weight = float(self.get_parameter('depth_weight').value)

        self.use_imu_compensation = bool(self.get_parameter('use_imu_compensation').value)

        self.width = int(self.grid_size_m / self.resolution)
        self.height = int(self.grid_size_m / self.resolution)
        self.origin = -self.grid_size_m / 2.0

        self.roll = 0.0
        self.pitch = 0.0
        self.yaw = 0.0
        self.have_imu = False

        self.z_sum = np.zeros((self.height, self.width), dtype=np.float32)
        self.z_weight = np.zeros((self.height, self.width), dtype=np.float32)

        self.lidar_sub = self.create_subscription(
            PointCloud2,
            self.lidar_cloud_topic,
            lambda msg: self.cloud_callback(msg, self.lidar_weight),
            5
        )

        self.depth_sub = self.create_subscription(
            PointCloud2,
            self.depth_cloud_topic,
            lambda msg: self.cloud_callback(msg, self.depth_weight),
            5
        )

        self.imu_sub = self.create_subscription(
            Imu,
            self.imu_topic,
            self.imu_callback,
            20
        )

        self.elevation_pub = self.create_publisher(OccupancyGrid, '/elevation_grid', 10)
        self.slope_pub = self.create_publisher(OccupancyGrid, '/slope_grid', 10)
        self.risk_pub = self.create_publisher(Float32, '/terrain_risk', 10)

        self.get_logger().info('Terrain mapper started')
        self.get_logger().info(f'Lidar cloud: {self.lidar_cloud_topic}')
        self.get_logger().info(f'Depth cloud: {self.depth_cloud_topic}')
        self.get_logger().info(f'IMU: {self.imu_topic}')

    def imu_callback(self, msg: Imu):
        q = msg.orientation
        self.roll, self.pitch, self.yaw = self.quaternion_to_euler(q.x, q.y, q.z, q.w)
        self.have_imu = True

    def quaternion_to_euler(self, x, y, z, w):
        t0 = +2.0 * (w * x + y * z)
        t1 = +1.0 - 2.0 * (x * x + y * y)
        roll = math.atan2(t0, t1)

        t2 = +2.0 * (w * y - z * x)
        t2 = max(min(t2, +1.0), -1.0)
        pitch = math.asin(t2)

        t3 = +2.0 * (w * z + x * y)
        t4 = +1.0 - 2.0 * (y * y + z * z)
        yaw = math.atan2(t3, t4)

        return roll, pitch, yaw

    def compensate_pitch_roll(self, x, y, z):
        if not self.use_imu_compensation or not self.have_imu:
            return x, y, z

        cr = math.cos(-self.roll)
        sr = math.sin(-self.roll)
        cp = math.cos(-self.pitch)
        sp = math.sin(-self.pitch)

        # Undo roll
        y1 = cr * y - sr * z
        z1 = sr * y + cr * z
        x1 = x

        # Undo pitch
        x2 = cp * x1 + sp * z1
        z2 = -sp * x1 + cp * z1
        y2 = y1

        return x2, y2, z2

    def cloud_callback(self, msg: PointCloud2, weight: float):
        self.z_sum.fill(0.0)
        self.z_weight.fill(0.0)

        for p in pc2.read_points(msg, field_names=('x', 'y', 'z'), skip_nans=True):
            x, y, z = float(p[0]), float(p[1]), float(p[2])

            x, y, z = self.compensate_pitch_roll(x, y, z)

            if z < self.min_z or z > self.max_z:
                continue

            ix = int((x - self.origin) / self.resolution)
            iy = int((y - self.origin) / self.resolution)

            if 0 <= ix < self.width and 0 <= iy < self.height:
                self.z_sum[iy, ix] += z * weight
                self.z_weight[iy, ix] += weight

        valid = self.z_weight > 0
        if not np.any(valid):
            return

        elevation = np.full((self.height, self.width), np.nan, dtype=np.float32)
        elevation[valid] = self.z_sum[valid] / self.z_weight[valid]

        slope_deg = self.compute_slope_degrees(elevation)
        risk_grid = self.slope_to_risk(slope_deg)

        self.publish_elevation_grid(msg.header.stamp, elevation)
        self.publish_slope_grid(msg.header.stamp, risk_grid)

        risk_msg = Float32()
        risk_msg.data = float(np.nanmax(risk_grid)) if np.any(~np.isnan(risk_grid)) else 0.0
        self.risk_pub.publish(risk_msg)

    def compute_slope_degrees(self, elevation):
        filled = elevation.copy()

        if np.all(np.isnan(filled)):
            return np.full_like(filled, np.nan)

        mean_z = np.nanmean(filled)
        filled[np.isnan(filled)] = mean_z

        dz_dy, dz_dx = np.gradient(filled, self.resolution, self.resolution)

        slope_rad = np.arctan(np.sqrt(dz_dx ** 2 + dz_dy ** 2))
        slope_deg = np.degrees(slope_rad)

        slope_deg[np.isnan(elevation)] = np.nan

        return slope_deg

    def slope_to_risk(self, slope_deg):
        risk = np.full_like(slope_deg, np.nan, dtype=np.float32)

        valid = ~np.isnan(slope_deg)

        risk[valid] = np.clip(
            100.0
            * (slope_deg[valid] - self.max_safe_slope_deg)
            / (self.max_danger_slope_deg - self.max_safe_slope_deg),
            0.0,
            100.0
        )

        return risk

    def publish_elevation_grid(self, stamp, elevation):
        msg = OccupancyGrid()
        msg.header.stamp = stamp
        msg.header.frame_id = self.map_frame

        msg.info.resolution = self.resolution
        msg.info.width = self.width
        msg.info.height = self.height
        msg.info.origin.position.x = self.origin
        msg.info.origin.position.y = self.origin
        msg.info.origin.position.z = 0.0
        msg.info.origin.orientation.w = 1.0

        data = []

        for val in elevation.flatten():
            if np.isnan(val):
                data.append(-1)
            else:
                scaled = int(
                    np.clip(
                        100.0 * (val - self.min_z) / (self.max_z - self.min_z),
                        0,
                        100
                    )
                )
                data.append(scaled)

        msg.data = data
        self.elevation_pub.publish(msg)

    def publish_slope_grid(self, stamp, risk_grid):
        msg = OccupancyGrid()
        msg.header.stamp = stamp
        msg.header.frame_id = self.map_frame

        msg.info.resolution = self.resolution
        msg.info.width = self.width
        msg.info.height = self.height
        msg.info.origin.position.x = self.origin
        msg.info.origin.position.y = self.origin
        msg.info.origin.position.z = 0.0
        msg.info.origin.orientation.w = 1.0

        data = []

        for val in risk_grid.flatten():
            if np.isnan(val):
                data.append(-1)
            else:
                data.append(int(np.clip(val, 0, 100)))

        msg.data = data
        self.slope_pub.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    node = TerrainMapper()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()