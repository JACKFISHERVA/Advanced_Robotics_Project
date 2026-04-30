#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Imu
from scipy.spatial.transform import Rotation as R
import numpy as np

class ImuFrameCorrector(Node):
    def __init__(self):
        super().__init__('imu_frame_corrector')

        self.sub = self.create_subscription(
            Imu,
            '/a200_0252/sensors/imu_0/data',
            self.cb,
            20
        )

        self.pub = self.create_publisher(
            Imu,
            '/a200_0252/sensors/imu_0/data_corrected',
            20
        )

        # Current raw data shows gravity mostly on +Y.
        # Rotate +Y into +Z.
        #self.rot = R.from_euler('y', 135, degrees=True) * R.from_euler('x', 90, degrees=True)
        #self.rot = R.from_euler('y', 1, degrees=True) *R.from_euler('z', 3, degrees=True) * R.from_euler('y', 90, degrees=True) * R.from_euler('z', -33.5, degrees=True)
        self.rot = R.from_euler('x', -2.7, degrees=True)* R.from_euler('y', 0.5, degrees=True) * R.from_euler('z', -33, degrees=True)


    def cb(self, msg):
        out = Imu()
        out.header = msg.header
        out.header.frame_id = 'imu_0_link'

        acc = np.array([
            msg.linear_acceleration.x,
            msg.linear_acceleration.y,
            msg.linear_acceleration.z
        ])

        gyro = np.array([
            msg.angular_velocity.x,
            msg.angular_velocity.y,
            msg.angular_velocity.z
        ])

        acc2 = self.rot.apply(acc)
        gyro2 = self.rot.apply(gyro)

        out.linear_acceleration.x = float(acc2[0])
        out.linear_acceleration.y = float(acc2[1])
        out.linear_acceleration.z = float(acc2[2])

        out.angular_velocity.x = float(gyro2[0])
        out.angular_velocity.y = float(gyro2[1])
        out.angular_velocity.z = float(gyro2[2])

        q_in = [
            msg.orientation.x,
            msg.orientation.y,
            msg.orientation.z,
            msg.orientation.w
        ]

        q_out = self.rot * R.from_quat(q_in)
        q = q_out.as_quat()

        out.orientation.x = float(q[0])
        out.orientation.y = float(q[1])
        out.orientation.z = float(q[2])
        out.orientation.w = float(q[3])

        out.orientation_covariance = msg.orientation_covariance
        out.angular_velocity_covariance = msg.angular_velocity_covariance
        out.linear_acceleration_covariance = msg.linear_acceleration_covariance

        self.pub.publish(out)

def main():
    rclpy.init()
    node = ImuFrameCorrector()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
