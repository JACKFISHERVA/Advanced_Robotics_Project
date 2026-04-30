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


class RobustImuPlaneVlp16Scan(Node):
    def __init__(self):
        super().__init__('robust_imu_plane_vlp16_scan')

        self.declare_parameter('tf_topic', '/a200_0252/tf')
        self.declare_parameter('tf_static_topic', '/a200_0252/tf_static')

        self.declare_parameter('imu_topic', '/a200_0252/sensors/imu_0/data_corrected')
        self.declare_parameter('cloud_topic', '/a200_0252/sensors/lidar3d_0/points')
        self.declare_parameter('scan_topic', '/a200_0252/sensors/lidar3d_0/imu_plane_scan')

        self.declare_parameter('base_frame', 'base_link')
        self.declare_parameter('lidar_frame', 'lidar3d_0_laser')

        # Default plane now matches standard VLP16 scan:
        # LiDAR XY plane, through LiDAR origin.
        self.declare_parameter('plane_point_mode', 'lidar_origin')
        self.declare_parameter('plane_distance_threshold', 0.20)
        self.declare_parameter('plane_offset', 0.0)

        # If true, use IMU-derived tilt only when it is sane.
        # If false, always use exact LiDAR XY scan plane.
        self.declare_parameter('use_imu_tilt', True)
        self.declare_parameter('imu_sanity_dot_threshold', 0.5)

        # Your IMU physical axes:
        # x forward, y up, z left
        self.declare_parameter('remove_yaw', True)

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

        self.plane_point_mode = self.get_parameter('plane_point_mode').value
        self.plane_threshold = float(self.get_parameter('plane_distance_threshold').value)
        self.plane_offset = float(self.get_parameter('plane_offset').value)

        self.use_imu_tilt = bool(self.get_parameter('use_imu_tilt').value)
        self.imu_sanity_dot_threshold = float(
            self.get_parameter('imu_sanity_dot_threshold').value
        )

        self.remove_yaw = bool(self.get_parameter('remove_yaw').value)

        self.angle_min = float(self.get_parameter('angle_min').value)
        self.angle_max = float(self.get_parameter('angle_max').value)
        self.angle_increment = float(self.get_parameter('angle_increment').value)
        self.range_min = float(self.get_parameter('range_min').value)
        self.range_max = float(self.get_parameter('range_max').value)

        self.latest_plane_normal_base = None

        self.tf_buffer = tf2_ros.Buffer(cache_time=Duration(seconds=30.0))

        self.create_subscription(
            TFMessage,
            self.tf_topic,
            self.tf_callback,
            100
        )

        self.create_subscription(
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

        self.get_logger().info('Robust IMU plane VLP16 scan node started')
        self.get_logger().info(f'TF topic: {self.tf_topic}')
        self.get_logger().info(f'TF static topic: {self.tf_static_topic}')
        self.get_logger().info(f'Cloud topic: {self.cloud_topic}')
        self.get_logger().info(f'IMU topic: {self.imu_topic}')
        self.get_logger().info(f'Scan topic: {self.scan_topic}')
        self.get_logger().info(f'Base frame: {self.base_frame}')
        self.get_logger().info(f'Lidar frame: {self.lidar_frame}')
        self.get_logger().info(f'Plane point mode: {self.plane_point_mode}')
        self.get_logger().info(f'Plane threshold: {self.plane_threshold}')
        self.get_logger().info(f'Use IMU tilt: {self.use_imu_tilt}')

    def tf_callback(self, msg):
        for transform in msg.transforms:
            try:
                self.tf_buffer.set_transform(transform, 'default_authority')
            except Exception as e:
                self.get_logger().warn(
                    f'Failed to store TF: {e}',
                    throttle_duration_sec=1.0
                )

    def tf_static_callback(self, msg):
        for transform in msg.transforms:
            try:
                self.tf_buffer.set_transform_static(transform, 'default_authority')
            except Exception as e:
                self.get_logger().warn(
                    f'Failed to store static TF: {e}',
                    throttle_duration_sec=1.0
                )

    def imu_cb(self, msg):
        q = msg.orientation
        quat = np.array([q.x, q.y, q.z, q.w], dtype=float)

        norm = np.linalg.norm(quat)
        if norm < 1e-6:
            self.get_logger().warn(
                'Invalid IMU quaternion',
                throttle_duration_sec=1.0
            )
            return

        quat /= norm

        try:
            imu_rot = R.from_quat(quat)

            # IMU physical axes:
            # x forward, y up, z left
            #
            # ROS base axes:
            # x forward, y left, z up
            imu_to_ros = np.array([
                [1.0, 0.0, 0.0],
                [0.0, 0.0, 1.0],
                [0.0, 1.0, 0.0]
            ])

            rot_ros_matrix = imu_to_ros @ imu_rot.as_matrix() @ imu_to_ros.T
            rot_ros = R.from_matrix(rot_ros_matrix)

            roll, pitch, yaw = rot_ros.as_euler('xyz', degrees=False)

            if self.remove_yaw:
                rot_for_plane = R.from_euler('xyz', [roll, pitch, 0.0])
            else:
                rot_for_plane = R.from_euler('xyz', [roll, pitch, yaw])

            # Ground/scan plane normal in ROS base frame.
            # Level robot gives [0, 0, 1].
            normal_base = rot_for_plane.apply(
                np.array([0.0, 0.0, 1.0], dtype=float)
            )

            n = np.linalg.norm(normal_base)
            if n < 1e-6:
                return

            self.latest_plane_normal_base = normal_base / n

        except Exception as e:
            self.get_logger().warn(
                f'IMU error: {e}',
                throttle_duration_sec=1.0
            )

    def lookup_transform(self, target_frame, source_frame):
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

            t = tf.transform.translation
            q = tf.transform.rotation

            trans = np.array([t.x, t.y, t.z], dtype=float)
            rot = R.from_quat([q.x, q.y, q.z, q.w])

            return trans, rot

        except Exception as e:
            self.get_logger().warn(
                f'Could not transform {source_frame} -> {target_frame}: {e}',
                throttle_duration_sec=1.0
            )
            return None, None

    def cloud_cb(self, msg):
        cloud_frame = msg.header.frame_id.strip('/')

        base_origin_in_lidar, base_rot_in_lidar = self.lookup_transform(
            cloud_frame,
            self.base_frame
        )

        if base_origin_in_lidar is None:
            return

        # Standard VLP16 scan plane:
        # LiDAR XY plane, normal is LiDAR +Z.
        standard_normal_lidar = np.array([0.0, 0.0, 1.0], dtype=float)

        if self.use_imu_tilt and self.latest_plane_normal_base is not None:
            # Convert base +Z into LiDAR frame.
            base_z_lidar = base_rot_in_lidar.apply(
                np.array([0.0, 0.0, 1.0], dtype=float)
            )
            base_z_lidar /= np.linalg.norm(base_z_lidar)

            # Convert IMU-derived tilted base normal into LiDAR frame.
            tilted_lidar = base_rot_in_lidar.apply(self.latest_plane_normal_base)
            tilted_lidar /= np.linalg.norm(tilted_lidar)

            # Use IMU tilt only if it is sane.
            # Otherwise fall back to the exact standard VLP16 scan plane.
            if np.dot(base_z_lidar, tilted_lidar) > self.imu_sanity_dot_threshold:
                plane_normal_lidar = tilted_lidar
            else:
                plane_normal_lidar = standard_normal_lidar
                self.get_logger().warn(
                    'IMU tilt rejected by sanity check; using LiDAR XY plane',
                    throttle_duration_sec=1.0
                )
        else:
            plane_normal_lidar = standard_normal_lidar

        # Default point is LiDAR origin so default plane matches standard scan.
        if self.plane_point_mode == 'lidar_origin':
            plane_point_lidar = np.array([0.0, 0.0, 0.0], dtype=float)
        elif self.plane_point_mode == 'base_origin':
            plane_point_lidar = base_origin_in_lidar
        else:
            self.get_logger().warn(
                f'Unknown plane_point_mode={self.plane_point_mode}, using lidar_origin',
                throttle_duration_sec=1.0
            )
            plane_point_lidar = np.array([0.0, 0.0, 0.0], dtype=float)

        plane_point_lidar = (
            plane_point_lidar +
            self.plane_offset * plane_normal_lidar
        )

        num_bins = int(
            math.ceil((self.angle_max - self.angle_min) / self.angle_increment)
        )

        ranges = np.full(num_bins, np.inf, dtype=np.float32)
        intensities = np.zeros(num_bins, dtype=np.float32)

        field_names = [field.name for field in msg.fields]
        has_intensity = 'intensity' in field_names
        read_fields = ('x', 'y', 'z', 'intensity') if has_intensity else ('x', 'y', 'z')

        total = 0
        used = 0
        plane_reject = 0
        range_reject = 0
        angle_reject = 0

        for p in pc2.read_points(msg, field_names=read_fields, skip_nans=True):
            x = float(p[0])
            y = float(p[1])
            z = float(p[2])
            intensity = float(p[3]) if has_intensity else 0.0

            total += 1

            if not math.isfinite(x) or not math.isfinite(y) or not math.isfinite(z):
                continue

            point = np.array([x, y, z], dtype=float)

            dist = float(np.dot(
                plane_normal_lidar,
                point - plane_point_lidar
            ))

            if abs(dist) > self.plane_threshold:
                plane_reject += 1
                continue

            scan_range = math.sqrt(x * x + y * y)

            if scan_range < self.range_min or scan_range > self.range_max:
                range_reject += 1
                continue

            angle = math.atan2(y, x)

            if angle < self.angle_min or angle > self.angle_max:
                angle_reject += 1
                continue

            idx = int((angle - self.angle_min) / self.angle_increment)

            if 0 <= idx < num_bins:
                if scan_range < ranges[idx]:
                    ranges[idx] = scan_range
                    intensities[idx] = intensity
                used += 1

        scan = LaserScan()
        scan.header.stamp = msg.header.stamp
        scan.header.frame_id = cloud_frame

        scan.angle_min = self.angle_min
        scan.angle_max = self.angle_min + num_bins * self.angle_increment
        scan.angle_increment = self.angle_increment
        scan.time_increment = 0.0
        scan.scan_time = 0.1
        scan.range_min = self.range_min
        scan.range_max = self.range_max
        scan.ranges = ranges.tolist()
        scan.intensities = intensities.tolist()

        self.scan_pub.publish(scan)

        self.get_logger().info(
            f'Published scan | total={total}, used={used}, '
            f'plane_reject={plane_reject}, range_reject={range_reject}, '
            f'angle_reject={angle_reject}',
            throttle_duration_sec=1.0
        )


def main(args=None):
    rclpy.init(args=args)
    node = RobustImuPlaneVlp16Scan()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()