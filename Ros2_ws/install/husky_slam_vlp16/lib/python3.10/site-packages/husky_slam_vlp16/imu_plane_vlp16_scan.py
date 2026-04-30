#!/usr/bin/env python3

import math
import numpy as np

import rclpy
from rclpy.node import Node
from rclpy.duration import Duration
from rclpy.qos import QoSProfile, DurabilityPolicy, HistoryPolicy

from sensor_msgs.msg import Imu, PointCloud2, LaserScan
from tf2_msgs.msg import TFMessage
import sensor_msgs_py.point_cloud2 as pc2

from scipy.spatial.transform import Rotation as R
import tf2_ros


class ImuPlaneVlp16Scan(Node):
    def __init__(self):
        super().__init__('imu_plane_vlp16_scan')

        self.declare_parameter('tf_topic', '/a200_0252/tf')
        self.declare_parameter('tf_static_topic', '/a200_0252/tf_static')

        self.declare_parameter('imu_topic', '/a200_0252/sensors/imu_0/data_corrected')
        self.declare_parameter('cloud_topic', '/a200_0252/sensors/lidar3d_0/points')
        self.declare_parameter('scan_topic', '/a200_0252/sensors/lidar3d_0/imu_plane_scan')

        self.declare_parameter('base_frame', 'base_link')
        self.declare_parameter('lidar_frame', 'lidar3d_0_laser')

        self.declare_parameter('plane_distance_threshold', 0.20)
        self.declare_parameter('plane_offset', 0.0)

        self.declare_parameter('angle_min', -math.pi)
        self.declare_parameter('angle_max', math.pi)
        self.declare_parameter('angle_increment', 0.007)
        self.declare_parameter('range_min', 0.15)
        self.declare_parameter('range_max', 40.0)

        self.tf_topic = self.get_parameter('tf_topic').value
        self.tf_static_topic = self.get_parameter('tf_static_topic').value

        self.imu_topic = self.get_parameter('imu_topic').value
        self.cloud_topic = self.get_parameter('cloud_topic').value
        self.scan_topic = self.get_parameter('scan_topic').value

        self.base_frame = self.get_parameter('base_frame').value.strip('/')
        self.lidar_frame = self.get_parameter('lidar_frame').value.strip('/')

        self.plane_threshold = float(self.get_parameter('plane_distance_threshold').value)
        self.plane_offset = float(self.get_parameter('plane_offset').value)

        self.angle_min = float(self.get_parameter('angle_min').value)
        self.angle_max = float(self.get_parameter('angle_max').value)
        self.angle_increment = float(self.get_parameter('angle_increment').value)
        self.range_min = float(self.get_parameter('range_min').value)
        self.range_max = float(self.get_parameter('range_max').value)

        self.latest_plane_normal_base = None

        self.tf_buffer = tf2_ros.Buffer(cache_time=Duration(seconds=30.0))

        self.tf_sub = self.create_subscription(
            TFMessage,
            self.tf_topic,
            self.tf_callback,
            100
        )

        self.tf_static_sub = self.create_subscription(
            TFMessage,
            self.tf_static_topic,
            self.tf_static_callback,
            QoSProfile(
                durability=DurabilityPolicy.TRANSIENT_LOCAL,
                history=HistoryPolicy.KEEP_LAST,
                depth=100
            )
        )

        self.create_subscription(Imu, self.imu_topic, self.imu_cb, 50)
        self.create_subscription(PointCloud2, self.cloud_topic, self.cloud_cb, 10)

        self.scan_pub = self.create_publisher(LaserScan, self.scan_topic, 10)

        self.get_logger().info('IMU plane VLP16 scan node started')
        self.get_logger().info(f'TF topic: {self.tf_topic}')
        self.get_logger().info(f'TF static topic: {self.tf_static_topic}')
        self.get_logger().info(f'Base frame: {self.base_frame}')
        self.get_logger().info(f'Lidar frame: {self.lidar_frame}')
        self.get_logger().info(f'Publishing scan: {self.scan_topic}')

    def imu_to_ros_vec(self, v):
        # Your IMU convention:
        # x forward, y up, z left
        #
        # ROS base convention:
        # x forward, y left, z up
        return np.array([
            v[0],
            v[2],
            v[1]
        ], dtype=float)

    def imu_cb(self, msg: Imu):
        q = msg.orientation
        quat = np.array([q.x, q.y, q.z, q.w], dtype=float)

        if np.linalg.norm(quat) < 1e-6:
            return

        imu_rot = R.from_quat(quat)

        # Plane is IMU X-Y plane.
        # Normal to that plane is IMU Z.
        normal_imu = imu_rot.apply(np.array([0.0, 0.0, 1.0]))

        normal_base = self.imu_to_ros_vec(normal_imu)
        n = np.linalg.norm(normal_base)

        if n < 1e-6:
            return

        self.latest_plane_normal_base = normal_base / n

    def tf_callback(self, msg: TFMessage):
        for transform in msg.transforms:
            try:
                self.tf_buffer.set_transform(transform, 'default_authority')
            except Exception as e:
                self.get_logger().warn(
                    f'Failed to store TF: {e}',
                    throttle_duration_sec=1.0
                )

    def tf_static_callback(self, msg: TFMessage):
        for transform in msg.transforms:
            try:
                self.tf_buffer.set_transform_static(transform, 'default_authority')
            except Exception as e:
                self.get_logger().warn(
                    f'Failed to store static TF: {e}',
                    throttle_duration_sec=1.0
                )

    def lookup_transform(self, target_frame, source_frame):
        # For static base_link <-> lidar transforms, latest time is most reliable.
        stamp = rclpy.time.Time()

        try:
            if not self.tf_buffer.can_transform(
                target_frame,
                source_frame,
                stamp,
                timeout=Duration(seconds=0.1)
            ):
                self.get_logger().warn(
                    f'TF not ready: {source_frame} -> {target_frame}',
                    throttle_duration_sec=1.0
                )
                return None, None

            tf = self.tf_buffer.lookup_transform(
                target_frame,
                source_frame,
                stamp
            )

        except Exception as e:
            self.get_logger().warn(
                f'Could not transform {source_frame} -> {target_frame}: {e}',
                throttle_duration_sec=1.0
            )
            return None, None

        t = tf.transform.translation
        q = tf.transform.rotation

        trans = np.array([t.x, t.y, t.z], dtype=float)
        rot = R.from_quat([q.x, q.y, q.z, q.w])

        return trans, rot

    def cloud_cb(self, msg: PointCloud2):
        if self.latest_plane_normal_base is None:
            self.get_logger().warn(
                'Waiting for IMU orientation...',
                throttle_duration_sec=1.0
            )
            return

        base_origin_in_lidar, base_rot_in_lidar = self.lookup_transform(
            self.lidar_frame,
            self.base_frame
        )

        if base_origin_in_lidar is None:
            return

        plane_normal_lidar = base_rot_in_lidar.apply(self.latest_plane_normal_base)
        plane_normal_lidar /= np.linalg.norm(plane_normal_lidar)

        plane_point_lidar = (
            base_origin_in_lidar +
            self.plane_offset * plane_normal_lidar
        )

        num_bins = int(
            math.ceil((self.angle_max - self.angle_min) / self.angle_increment)
        )

        ranges = [math.inf] * num_bins

        kept = 0
        total = 0

        for p in pc2.read_points(
            msg,
            field_names=('x', 'y', 'z'),
            skip_nans=True
        ):
            x = float(p[0])
            y = float(p[1])
            z = float(p[2])

            total += 1

            point = np.array([x, y, z], dtype=float)

            distance_to_plane = np.dot(
                plane_normal_lidar,
                point - plane_point_lidar
            )

            if abs(distance_to_plane) > self.plane_threshold:
                continue

            scan_range = math.sqrt(x * x + y * y)

            if scan_range < self.range_min or scan_range > self.range_max:
                continue

            angle = math.atan2(y, x)

            if angle < self.angle_min or angle > self.angle_max:
                continue

            idx = int((angle - self.angle_min) / self.angle_increment)

            if 0 <= idx < num_bins:
                if scan_range < ranges[idx]:
                    ranges[idx] = scan_range
                    kept += 1

        scan = LaserScan()
        scan.header.stamp = msg.header.stamp
        scan.header.frame_id = self.lidar_frame

        scan.angle_min = self.angle_min
        scan.angle_max = self.angle_min + num_bins * self.angle_increment
        scan.angle_increment = self.angle_increment
        scan.time_increment = 0.0
        scan.scan_time = 0.1
        scan.range_min = self.range_min
        scan.range_max = self.range_max
        scan.ranges = ranges
        scan.intensities = []

        self.scan_pub.publish(scan)

        self.get_logger().info(
            f'Published scan: kept {kept}/{total} points',
            throttle_duration_sec=1.0
        )


def main(args=None):
    rclpy.init(args=args)
    node = ImuPlaneVlp16Scan()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()