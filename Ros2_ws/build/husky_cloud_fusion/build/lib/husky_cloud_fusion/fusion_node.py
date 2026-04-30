#!/usr/bin/env python3

import rclpy
from rclpy.node import Node

from sensor_msgs.msg import PointCloud2
from message_filters import Subscriber, ApproximateTimeSynchronizer

import tf2_ros
import tf2_sensor_msgs.tf2_sensor_msgs as tf2_sm


class CloudFusion(Node):

    def __init__(self):
        super().__init__('cloud_fusion')

        self.target_frame = 'base_link'

        # TF buffer
        self.tf_buffer = tf2_ros.Buffer()
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer, self)

        # Subscribers (time synced)
        self.lidar_sub = Subscriber(self, PointCloud2, '/a200_0000/sensors/lidar3d_0/points')
        self.depth_sub = Subscriber(self, PointCloud2, '/a200_0000/sensors/camera_0/points')

        self.sync = ApproximateTimeSynchronizer(
            [self.lidar_sub, self.depth_sub],
            queue_size=10,
            slop=0.1
        )
        self.sync.registerCallback(self.callback)

        self.pub = self.create_publisher(PointCloud2, '/fused_cloud', 10)

        self.get_logger().info("Cloud fusion node started")

    def transform_cloud(self, cloud):
        try:
            transform = self.tf_buffer.lookup_transform(
                self.target_frame,
                cloud.header.frame_id,
                rclpy.time.Time())
            return tf2_sm.do_transform_cloud(cloud, transform)
        except Exception as e:
            self.get_logger().warn(str(e))
            return None

    def callback(self, lidar_cloud, depth_cloud):
        lidar_tf = self.transform_cloud(lidar_cloud)
        depth_tf = self.transform_cloud(depth_cloud)
        self.get_logger().info(lidar_tf)
        self.get_logger().info(depth_tf)

        if lidar_tf is None or depth_tf is None:
            return

        fused = self.concatenate_clouds(lidar_tf, depth_tf)
        fused.header.frame_id = self.target_frame
        self.pub.publish(fused)

    def concatenate_clouds(self, c1, c2):
        # Simple raw concatenation of PointCloud2 data
        from sensor_msgs_py.point_cloud2 import read_points, create_cloud
        import sensor_msgs.msg as sm

        points = list(read_points(c1, skip_nans=True)) + \
                 list(read_points(c2, skip_nans=True))

        return create_cloud(c1.header, c1.fields, points)


def main():
    rclpy.init()
    node = CloudFusion()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
