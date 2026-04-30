#!/usr/bin/env python3

import rclpy
import cv2
import numpy as np

from rclpy.node import Node
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
from message_filters import Subscriber, ApproximateTimeSynchronizer
from ros2_sam.sam_client import SAMClient
from ros2_sam.utils import show_box, show_mask, show_points

class GlassSegmenter(Node):

    def __init__(self):
        super().__init__('glass_segmenter')

        self.bridge = CvBridge()
        self.sam = SAMClient("sam_client")

        # Sync RGB + Depth
        self.rgb_sub = Subscriber(self, Image, '/a200_0252/sensors/camera_0/color/image')
        self.depth_sub = Subscriber(self, Image, '/a200_0252/sensors/camera_0/depth/image')

        self.ts = ApproximateTimeSynchronizer(
            [self.rgb_sub, self.depth_sub],
            10, 0.1)
        self.ts.registerCallback(self.synced_cb)

        self.pub = self.create_publisher(Image, '/glass_mask', 10)

        self.get_logger().info("Glass segmenter (RealSense) started.")

    # ---------------------------------------
    # Step 1: Find glass via depth anomaly
    # ---------------------------------------
    def find_glass_bbox_from_depth(self, depth_img):
        depth = depth_img.copy()

        # Normalize invalid / strange depth
        invalid = (depth == 0) | np.isnan(depth)

        # Also detect "background through glass"
        far = depth > np.percentile(depth[depth > 0], 90)

        anomaly = invalid | far
        anomaly = anomaly.astype(np.uint8) * 255

        # Clean noise
        kernel = np.ones((7, 7), np.uint8)
        anomaly = cv2.morphologyEx(anomaly, cv2.MORPH_CLOSE, kernel)

        # Find largest blob
        contours, _ = cv2.findContours(anomaly, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        if not contours:
            return None

        c = max(contours, key=cv2.contourArea)
        x, y, w, h = cv2.boundingRect(c)

        if w * h < 20000:  # too small
            return None

        return [x, y, x + w, y + h]

    # ---------------------------------------
    # Step 2: Synced callback
    # ---------------------------------------
    def synced_cb(self, rgb_msg, depth_msg):
        rgb = self.bridge.imgmsg_to_cv2(rgb_msg, 'bgr8')
        depth = self.bridge.imgmsg_to_cv2(depth_msg, desired_encoding='passthrough')

        bbox = self.find_glass_bbox_from_depth(depth)
        if bbox is None:
            return

        x1, y1, x2, y2 = bbox
        #rgb = np.ascontiguousarray(rgb)
        #depth = np.ascontiguousarray(depth)
        #self.get_logger().info(rgb)
        #print([x1,y1,x2,y2])
        try:
            masks, scores = self.sam.sync_segment_request(
                rgb,
                points = np.array([[320, 240]]),
                labels = np.array([0]),
                boxes= np.array([x1, y1, x2, y2])
            )

            if not masks:
                return

            mask = masks[np.argmax(scores)].astype(np.uint8) * 255

            mask_msg = self.bridge.cv2_to_imgmsg(mask, encoding='mono8')
            mask_msg.header.frame_id = "camera_glass_mask"
            self.pub.publish(mask_msg)

        except Exception as e:
            self.get_logger().error(f"SAM failed: {e}")


def main(args=None):
    rclpy.init(args=args)
    node = GlassSegmenter()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()