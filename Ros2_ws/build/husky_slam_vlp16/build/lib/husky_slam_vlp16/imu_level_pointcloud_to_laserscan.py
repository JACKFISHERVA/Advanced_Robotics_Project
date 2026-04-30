#!/usr/bin/env python3

import math
import numpy as np

import rclpy
from rclpy.node import Node
from rclpy.duration import Duration

from sensor_msgs.msg import PointCloud2, Imu, LaserScan
import sensor_msgs_py.point_cloud2 as pc2

import tf2_ros
from scipy.spatial.transform import Rotation as R
from rclpy.qos import QoSProfile, DurabilityPolicy, HistoryPolicy
from tf2_msgs.msg import TFMessage


class ImuLevelPointCloudToLaserScan(Node):
    def __init__(self):
        super().__init__("imu_level_pointcloud_to_laserscan")

        self.declare_parameter("cloud_topic", "/a200_0252/sensors/lidar3d_0/points")
        self.declare_parameter("imu_topic", "/a200_0252/sensors/imu_0/data_corrected")
        self.declare_parameter("scan_topic", "/a200_0252/sensors/lidar3d_0/imu_scan")

        self.declare_parameter("processing_frame", "base_link")
        self.declare_parameter("target_frame", "base_link")

        self.declare_parameter("use_imu_leveling", True)
        self.declare_parameter("use_height_filter", False)

        self.declare_parameter("angle_min", -math.pi)
        self.declare_parameter("angle_max", math.pi)
        self.declare_parameter("angle_increment", math.radians(0.5))

        self.declare_parameter("range_min", 0.10)
        self.declare_parameter("range_max", 100.0)

        self.declare_parameter("min_height", -2.0)
        self.declare_parameter("max_height", 2.0)

        self.declare_parameter("use_yaw", False)

        self.cloud_topic = self.get_parameter("cloud_topic").value
        self.imu_topic = self.get_parameter("imu_topic").value
        self.scan_topic = self.get_parameter("scan_topic").value
        self.processing_frame = self.get_parameter("processing_frame").value
        self.target_frame = self.get_parameter("target_frame").value

        self.use_imu_leveling = self.get_parameter("use_imu_leveling").value
        self.use_height_filter = self.get_parameter("use_height_filter").value

        self.angle_min = self.get_parameter("angle_min").value
        self.angle_max = self.get_parameter("angle_max").value
        self.angle_increment = self.get_parameter("angle_increment").value

        self.range_min = self.get_parameter("range_min").value
        self.range_max = self.get_parameter("range_max").value

        self.min_height = self.get_parameter("min_height").value
        self.max_height = self.get_parameter("max_height").value

        self.use_yaw = self.get_parameter("use_yaw").value

        self.latest_rotation = R.identity()

        self.tf_buffer = tf2_ros.Buffer()

        self.tf_sub = self.create_subscription(
            TFMessage,
            "/a200_0252/tf",
            self.tf_callback,
            100
        )

        self.tf_static_sub = self.create_subscription(
            TFMessage,
            "/a200_0252/tf_static",
            self.tf_static_callback,
            QoSProfile(
                durability=DurabilityPolicy.TRANSIENT_LOCAL,
                history=HistoryPolicy.KEEP_LAST,
                depth=100
            )
        )

        self.create_subscription(Imu, self.imu_topic, self.imu_callback, 50)
        self.create_subscription(PointCloud2, self.cloud_topic, self.cloud_callback, 10)

        self.scan_pub = self.create_publisher(LaserScan, self.scan_topic, 10)

        self.get_logger().info("TF-based IMU-leveled PointCloud2 to LaserScan node started")
        self.get_logger().info(f"Cloud input: {self.cloud_topic}")
        self.get_logger().info(f"IMU input: {self.imu_topic}")
        self.get_logger().info(f"Scan output: {self.scan_topic}")
        self.get_logger().info(f"Processing frame: {self.processing_frame}")

    def imu_callback(self, msg: Imu):
        q = msg.orientation

        norm = math.sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w)
        if norm < 1e-6:
            self.get_logger().warn("Invalid IMU quaternion")
            return

        quat = [
            q.x / norm,
            q.y / norm,
            q.z / norm,
            q.w / norm
        ]

        try:
            rot_imu = R.from_quat(quat)

            # IMU physical frame:
            # X forward, Y up, Z right
            #
            # ROS frame:
            # X forward, Y left, Z up
            #
            # Mapping:
            # x_ros =  x_imu
            # y_ros = -z_imu
            # z_ros =  y_imu
            imu_to_ros = np.array([
                [1.0,  0.0,  0.0],
                [0.0,  0.0, -1.0],
                [0.0,  1.0,  0.0]
            ])

            R_imu = rot_imu.as_matrix()
            R_ros = imu_to_ros @ R_imu @ imu_to_ros.T

            rot_ros = R.from_matrix(R_ros)

            roll, pitch, yaw = rot_ros.as_euler("xyz", degrees=False)

            if self.use_yaw:
                self.latest_rotation = R.from_euler("xyz", [roll, pitch, yaw])
            else:
                self.latest_rotation = R.from_euler("xyz", [roll, pitch, 0.0])

        except Exception as e:
            self.get_logger().warn(f"IMU rotation error: {e}")

    def get_cloud_transform(self, msg):
        try:
            tf = self.tf_buffer.lookup_transform(
                self.processing_frame,
                msg.header.frame_id,
                rclpy.time.Time(),
                timeout=Duration(seconds=0.2)
            )

            t = tf.transform.translation
            q = tf.transform.rotation

            trans = np.array([t.x, t.y, t.z], dtype=float)
            rot = R.from_quat([q.x, q.y, q.z, q.w])

            return rot, trans

        except Exception as e:
            self.get_logger().warn(
                f"Could not transform cloud from {msg.header.frame_id} "
                f"to {self.processing_frame}: {e}"
            )
            return None, None

    def cloud_callback(self, msg: PointCloud2):
        tf_rot, tf_trans = self.get_cloud_transform(msg)
        if tf_rot is None:
            return

        num_bins = int(math.ceil((self.angle_max - self.angle_min) / self.angle_increment))
        ranges = np.full(num_bins, np.inf, dtype=np.float32)
        intensities = np.zeros(num_bins, dtype=np.float32)

        if self.use_imu_leveling:
            leveling_rotation = self.latest_rotation.inv()
        else:
            leveling_rotation = R.identity()

        field_names = [field.name for field in msg.fields]
        has_intensity = "intensity" in field_names

        if has_intensity:
            read_fields = ("x", "y", "z", "intensity")
        else:
            read_fields = ("x", "y", "z")

        count_in = 0
        count_used = 0
        count_height_reject = 0
        count_range_reject = 0
        count_angle_reject = 0

        for p in pc2.read_points(msg, field_names=read_fields, skip_nans=True):
            x = float(p[0])
            y = float(p[1])
            z = float(p[2])

            if has_intensity:
                intensity = float(p[3])
            else:
                intensity = 0.0

            count_in += 1

            if not math.isfinite(x) or not math.isfinite(y) or not math.isfinite(z):
                continue

            # 1. LiDAR frame → base_link / processing_frame
            #px, py, pz = tf_rot.apply([x, y, z]) + tf_trans
            px, py, pz = x, y, z

            # 2. Apply IMU leveling in processing frame
            lx, ly, lz = leveling_rotation.apply([px, py, pz])

            if self.use_height_filter:
                if lz < self.min_height or lz > self.max_height:
                    count_height_reject += 1
                    continue

            # 3. Convert leveled 3D point to 2D LaserScan
            r = math.sqrt(lx*lx + ly*ly + lz*lz)

            if r < self.range_min or r > self.range_max:
                count_range_reject += 1
                continue

            angle = math.atan2(ly, lx)

            if angle < self.angle_min or angle > self.angle_max:
                count_angle_reject += 1
                continue

            index = int((angle - self.angle_min) / self.angle_increment)
            index = max(0, min(index, num_bins - 1))

            if r < ranges[index]:
                ranges[index] = r
                intensities[index] = intensity

            count_used += 1

        scan = LaserScan()
        scan.header.stamp = msg.header.stamp
        scan.header.frame_id = self.target_frame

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
            f"Cloud in: {count_in}, used: {count_used}, "
            f"height rejected: {count_height_reject}, "
            f"range rejected: {count_range_reject}, "
            f"angle rejected: {count_angle_reject}"
        )
    def tf_callback(self, msg):
        for transform in msg.transforms:
            self.tf_buffer.set_transform(transform, "namespaced_tf")

    def tf_static_callback(self, msg):
        for transform in msg.transforms:
            self.tf_buffer.set_transform_static(transform, "namespaced_tf_static")

def main(args=None):
    rclpy.init(args=args)
    node = ImuLevelPointCloudToLaserScan()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()