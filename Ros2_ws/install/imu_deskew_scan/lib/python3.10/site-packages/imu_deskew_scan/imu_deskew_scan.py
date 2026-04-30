#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import PointCloud2, Imu, LaserScan
import sensor_msgs_py.point_cloud2 as pc2
import numpy as np
import math
from scipy.spatial.transform import Rotation as R


class ImuDeskewScan(Node):

    def __init__(self):
        super().__init__('imu_deskew_scan')

        # IMU (NOT applied yet until verified)
        self.orientation = R.identity()

        self.create_subscription(
            Imu,
            '/a200_0252/sensors/imu_0/data',
            self.imu_cb,
            10
        )

        self.create_subscription(
            PointCloud2,
            '/a200_0252/sensors/lidar3d_0/points',
            self.cloud_cb,
            10
        )

        self.pub = self.create_publisher(LaserScan, '/Adapted_scan', 10)

        # Scan settings (standard SLAM Toolbox friendly)
        self.angle_min = -math.pi
        self.angle_max = math.pi
        self.angle_increment = math.radians(0.25)

        self.num_bins = int((self.angle_max - self.angle_min) /
                            self.angle_increment)

    # ---------------- IMU (stored but NOT used yet) ----------------
    def imu_cb(self, msg: Imu):
        q = msg.orientation

        norm = math.sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w)
        if norm == 0:
            return

        self.orientation = R.from_quat([
            q.x / norm,
            q.y / norm,
            q.z / norm,
            q.w / norm
        ])

    # ---------------- MAIN ----------------
    def cloud_cb(self, cloud: PointCloud2):

        ranges = np.full(self.num_bins, np.inf)
        valid = 0
        total = 0

        for x, y, z in pc2.read_points(
            cloud,
            field_names=("x", "y", "z"),
            skip_nans=True
        ):

            total += 1

            # basic sanity check ONLY (no IMU yet)
            if not np.isfinite(x) or not np.isfinite(y) or not np.isfinite(z):
                continue

            r = math.sqrt(x*x + y*y + z*z)

            if r < 0.2 or r > 80.0:
                continue

            # project directly (NO IMU transform yet)
            angle = math.atan2(y, x)
            dist = math.sqrt(x*x + y*y)

            idx = int((angle - self.angle_min) /
                      self.angle_increment)

            if 0 <= idx < self.num_bins:
                if dist < ranges[idx]:
                    ranges[idx] = dist
                    valid += 1

        # ---------------- DEBUG ----------------
        self.get_logger().info(
            f"valid={valid} total={total} coverage={valid/max(total,1):.3f}"
        )

        # If this is zero → problem is upstream (LiDAR driver)
        if valid == 0:
            self.get_logger().error("NO VALID POINTS PASSED FILTERING")
            return

        # ---------------- BUILD SCAN ----------------
        scan = LaserScan()
        scan.header = cloud.header
        scan.header.frame_id = "base_laser"

        scan.angle_min = self.angle_min
        scan.angle_max = self.angle_max
        scan.angle_increment = self.angle_increment

        scan.range_min = 0.2
        scan.range_max = 80.0

        scan.ranges = [
            float(r) if np.isfinite(r) else float('inf')
            for r in ranges
        ]

        self.pub.publish(scan)


def main():
    rclpy.init()
    node = ImuDeskewScan()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()