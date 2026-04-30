#!/usr/bin/env python3

import rclpy
import random
import math
from rclpy.node import Node
from geometry_msgs.msg import Twist
from sensor_msgs.msg import LaserScan

class Wanderer(Node):

    def __init__(self):
        super().__init__('wanderer')

        self.pub = self.create_publisher(
            Twist,
            '/a200_0252/cmd_vel', #'/a200_0000/platform/cmd_vel_unstamped',
            10)

        self.create_subscription(
            LaserScan,
            '/a200_0252/sensors/lidar3d_0/scan', #/a200_0000/sensors/lidar3d_0/scan',
            self.scan_callback,
            10)

        self.right_obstacle = False
        self.left_obstacle = False
        self.min_angle_limit = -1*math.pi *(45)/180
        self.max_angle_limit = math.pi * (45)/180
        self.timer = self.create_timer(0.1, self.move)

    def scan_callback(self, msg):
        start_index_right = int((0 - msg.angle_min) / msg.angle_increment)
        end_index_right = int((self.max_angle_limit - msg.angle_min) / msg.angle_increment)
        start_index_left = int((self.min_angle_limit - msg.angle_min) / msg.angle_increment)
        end_index_left = int((0- msg.angle_min) / msg.angle_increment)

        # Clamp indices to valid range
        start_index_right = max(0, start_index_right)
        end_index_right = min(len(msg.ranges) - 1, end_index_right)
        start_index_left = max(0, start_index_left)
        end_index_left = min(len(msg.ranges) - 1, end_index_left)

        start_right = min(start_index_right, end_index_right)
        end_right = max(start_index_right, end_index_right)
        start_left = min(start_index_left, end_index_left)
        end_left = max(start_index_left, end_index_left)
        right_ranges = msg.ranges[start_right:end_right]
        left_ranges = msg.ranges[start_left:end_left]

        right_ranges = [r for r in right_ranges if not math.isinf(r)]
        left_ranges = [r for r in left_ranges if not math.isinf(r)]
        if len(left_ranges) == 0:
            self.left_obstacle = False
            return
        if len(right_ranges) == 0:
            self.right_obstacle = False
            return
        
        min_left = min(left_ranges)
        min_right = min(right_ranges)

        if min_left < 1.5:
            self.left_obstacle = True
        elif min_right < 1.5:
            self.right_obstacle = True
        else:
            self.left_obstacle = False
            self.right_obstacle = False

        self.get_logger().info(f'Min left obstacle distance: {min_left:.2f}')
        self.get_logger().info(f'Min right obstacle distance: {min_right:.2f}')

    def move(self):
        msg = Twist()

        if self.left_obstacle:
            msg.linear.x = 0.5
            
            msg.angular.z = random.uniform(0, 6)
        elif self.right_obstacle:
            msg.linear.x = 0.5
            
            msg.angular.z = random.uniform(-6, 0)
        else:
            msg.linear.x = 0.5
            msg.angular.z = 0.0

        self.pub.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = Wanderer()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
