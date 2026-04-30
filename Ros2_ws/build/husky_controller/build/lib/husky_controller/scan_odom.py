#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import LaserScan
from nav_msgs.msg import Odometry

class ScanOdomSub(Node):

    def __init__(self):
        super().__init__('scan_odom_sub')

        self.create_subscription(
            LaserScan,
            '/a200_0252/sensors/lidar3d_0/scan',
            self.scan_callback,
            10)

        self.create_subscription(
            Odometry,
            '/a200_0252/platform/odom',
            self.odom_callback,
            10)

    def scan_callback(self, msg):
        min_dist = min(msg.ranges)
        self.get_logger().info(f'Min obstacle distance: {min_dist:.2f}')

    def odom_callback(self, msg):
        x = msg.pose.pose.position.x
        y = msg.pose.pose.position.y
        #self.get_logger().info(f'Robot position: x={x:.2f}, y={y:.2f}')

def main(args=None):
    rclpy.init(args=args)
    node = ScanOdomSub()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
