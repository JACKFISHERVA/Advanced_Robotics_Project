#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist

class CircleDrive(Node):

    def __init__(self):
        super().__init__('circle_drive')
        self.pub = self.create_publisher(
            Twist,
            '/a200_0252/cmd_vel', #a200_0000/platform/cmd_vel_unstamped
            10
        )
        self.timer = self.create_timer(0.1, self.drive)

    def drive(self):
        msg = Twist()
        msg.linear.x = 1.0      # forward speed
        msg.angular.z = 0.5     # turning speed
        self.pub.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = CircleDrive()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
