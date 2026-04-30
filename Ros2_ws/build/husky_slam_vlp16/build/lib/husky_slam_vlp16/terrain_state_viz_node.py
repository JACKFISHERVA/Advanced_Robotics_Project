#!/usr/bin/env python3

import math
import numpy as np

import rclpy
from rclpy.node import Node

from sensor_msgs.msg import Imu, PointCloud2
from visualization_msgs.msg import Marker
from geometry_msgs.msg import Point
import sensor_msgs_py.point_cloud2 as pc2

from scipy.spatial.transform import Rotation as R


class TerrainStateViz(Node):
    def __init__(self):
        super().__init__("terrain_state_viz")

        self.roll = 0.0
        self.pitch = 0.0
        self.yaw = 0.0

        self.terrain_z = 0.0
        self.terrain_roll = 0.0
        self.terrain_pitch = 0.0

        self.have_cloud = False

        self.create_subscription(
            Imu,
            "/a200_0252/sensors/imu_0/data",
            self.imu_cb,
            20
        )

        self.create_subscription(
            PointCloud2,
            "/a200_0252/sensors/lidar3d_0/points",
            self.cloud_cb,
            10
        )

        self.marker_pub = self.create_publisher(
            Marker,
            "/terrain_state_marker",
            10
        )

        self.timer = self.create_timer(0.1, self.publish_marker)

    def imu_cb(self, msg):
        q = msg.orientation
        quat = [q.x, q.y, q.z, q.w]

        r = R.from_quat(quat)
        self.roll, self.pitch, self.yaw = r.as_euler("xyz", degrees=False)

    def cloud_cb(self, msg):
        points = []

        for p in pc2.read_points(
            msg,
            field_names=("x", "y", "z"),
            skip_nans=True
        ):
            x, y, z = float(p[0]), float(p[1]), float(p[2])

            # Keep points near the robot footprint
            if -1.0 < x < 1.0 and -0.8 < y < 0.8 and -2.0 < z < 2.0:
                points.append([x, y, z])

        if len(points) < 30:
            return

        pts = np.array(points)

        x = pts[:, 0]
        y = pts[:, 1]
        z = pts[:, 2]

        # Fit ground plane:
        # z = ax + by + c
        A = np.c_[x, y, np.ones_like(x)]

        try:
            coeff, _, _, _ = np.linalg.lstsq(A, z, rcond=None)
        except np.linalg.LinAlgError:
            return

        a, b, c = coeff

        self.terrain_z = float(c)

        # Plane slope converted to roll/pitch estimate
        self.terrain_pitch = math.atan(a)
        self.terrain_roll = -math.atan(b)

        self.have_cloud = True

    def publish_marker(self):
        marker = Marker()
        marker.header.frame_id = "a200_0252/sensors/lidar3d_0_link"
        marker.header.stamp = self.get_clock().now().to_msg()

        marker.ns = "terrain_state"
        marker.id = 0
        marker.type = Marker.TEXT_VIEW_FACING
        marker.action = Marker.ADD

        marker.pose.position.x = 0.0
        marker.pose.position.y = 0.0
        marker.pose.position.z = 1.0

        marker.scale.z = 0.25

        marker.color.r = 1.0
        marker.color.g = 1.0
        marker.color.b = 1.0
        marker.color.a = 1.0

        marker.text = (
            f"IMU Roll:  {math.degrees(self.roll):.2f} deg\n"
            f"IMU Pitch: {math.degrees(self.pitch):.2f} deg\n"
            f"IMU Yaw:   {math.degrees(self.yaw):.2f} deg\n\n"
            f"VLP16 Terrain Z:     {self.terrain_z:.2f} m\n"
            f"VLP16 Terrain Roll:  {math.degrees(self.terrain_roll):.2f} deg\n"
            f"VLP16 Terrain Pitch: {math.degrees(self.terrain_pitch):.2f} deg"
        )

        self.marker_pub.publish(marker)


def main(args=None):
    rclpy.init(args=args)
    node = TerrainStateViz()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()
