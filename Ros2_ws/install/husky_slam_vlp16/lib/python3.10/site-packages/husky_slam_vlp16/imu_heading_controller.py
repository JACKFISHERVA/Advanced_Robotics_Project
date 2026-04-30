#!/usr/bin/env python3

import math
import rclpy
from rclpy.node import Node

from sensor_msgs.msg import Imu
from geometry_msgs.msg import Twist


class ImuHeadingController(Node):
    def __init__(self):
        super().__init__('imu_heading_controller')

        self.declare_parameter('imu_topic', '/a200_0252/sensors/imu_0/data')
        self.declare_parameter('cmd_vel_topic', '/a200_0252/cmd_vel')
        self.declare_parameter('target_yaw_deg', 0.0)
        self.declare_parameter('linear_speed', 0.0)
        self.declare_parameter('kp_yaw', 1.2)
        self.declare_parameter('max_angular_speed', 0.6)

        self.target_yaw = math.radians(
            float(self.get_parameter('target_yaw_deg').value)
        )
        self.linear_speed = float(self.get_parameter('linear_speed').value)
        self.kp_yaw = float(self.get_parameter('kp_yaw').value)
        self.max_angular_speed = float(self.get_parameter('max_angular_speed').value)

        self.cmd_pub = self.create_publisher(
            Twist,
            self.get_parameter('cmd_vel_topic').value,
            10
        )

        self.imu_sub = self.create_subscription(
            Imu,
            self.get_parameter('imu_topic').value,
            self.imu_callback,
            20
        )

    def imu_callback(self, msg):
        q = msg.orientation
        roll, pitch, yaw = self.quaternion_to_euler(q.x, q.y, q.z, q.w)

        error = self.angle_wrap(self.target_yaw - yaw)

        cmd = Twist()
        cmd.linear.x = self.linear_speed
        cmd.angular.z = max(
            min(self.kp_yaw * error, self.max_angular_speed),
            -self.max_angular_speed
        )

        self.cmd_pub.publish(cmd)

    def quaternion_to_euler(self, x, y, z, w):
        t0 = 2.0 * (w * x + y * z)
        t1 = 1.0 - 2.0 * (x * x + y * y)
        roll = math.atan2(t0, t1)

        t2 = 2.0 * (w * y - z * x)
        t2 = max(min(t2, 1.0), -1.0)
        pitch = math.asin(t2)

        t3 = 2.0 * (w * z + x * y)
        t4 = 1.0 - 2.0 * (y * y + z * z)
        yaw = math.atan2(t3, t4)

        return roll, pitch, yaw

    def angle_wrap(self, angle):
        return math.atan2(math.sin(angle), math.cos(angle))


def main(args=None):
    rclpy.init(args=args)
    node = ImuHeadingController()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()

