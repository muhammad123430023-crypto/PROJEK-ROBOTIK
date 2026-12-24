import rclpy
from rclpy.node import Node
from std_msgs.msg import String


class CabinetSubscriber(Node):
    def __init__(self):
        super().__init__('cabinet_subscriber')
        self.subscription = self.create_subscription(
            String,
            'cabinet_door_topic',
            self.listener_callback,
            10,
        )
        self.get_logger().info(
            'Monitoring kondisi ruang / lemari obat aktif.'
        )

    def listener_callback(self, msg):
        try:
            suhu_str, dist_str, status_str = msg.data.split(',')
            suhu = float(suhu_str)
            dist = float(dist_str)
            status = int(status_str)
        except (ValueError, TypeError):
            self.get_logger().warning(
                f'Format pesan tidak valid: {msg.data!r}'
            )
            return

        if status == 4:
            self.get_logger().error(
                f'[ERROR SENSOR] Suhu: {suhu:.1f} C | Jarak: {dist:.1f} cm'
            )
        elif status == 3:
            self.get_logger().error(
                f'[KRITIS] Pintu terbuka dan suhu abnormal | '
                f'Jarak: {dist:.1f} cm | Suhu: {suhu:.1f} C'
            )
        elif status == 1:
            self.get_logger().warning(
                f'[PERINGATAN PINTU] Jarak: {dist:.1f} cm | '
                f'Suhu: {suhu:.1f} C'
            )
        elif status == 2:
            self.get_logger().warning(
                f'[PERINGATAN SUHU] Suhu: {suhu:.1f} C | '
                f'Jarak: {dist:.1f} cm'
            )
        elif status == 0:
            self.get_logger().info(
                f'[AMAN] Suhu: {suhu:.1f} C | Jarak pintu: {dist:.1f} cm'
            )
        else:
            self.get_logger().warning(
                f'[STATUS TIDAK DIKENAL: {status}] {msg.data}'
            )


def main(args=None):
    rclpy.init(args=args)
    node = CabinetSubscriber()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
