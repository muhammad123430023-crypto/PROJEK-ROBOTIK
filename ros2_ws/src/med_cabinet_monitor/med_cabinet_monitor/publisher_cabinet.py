import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import serial
import serial.tools.list_ports


def detect_esp32_port(fallback='COM9'):
    """Find a likely ESP32 serial port, or use the configured fallback."""
    for port in serial.tools.list_ports.comports():
        desc = (port.description or '').lower()
        if any(k in desc for k in ['cp210', 'ch340', 'usb serial', 'uart']):
            return port.device
    return fallback


class CabinetPublisher(Node):
    def __init__(self):
        super().__init__('cabinet_publisher')
        self.publisher_ = self.create_publisher(
            String, 'cabinet_door_topic', 10
        )
        port = detect_esp32_port('COM9')
        self.serial_port = serial.Serial(port, 115200, timeout=1)
        self.get_logger().info(
            f'Terhubung ke ESP32 pada port: {port}'
        )
        self.timer = self.create_timer(0.5, self.publish_data)

    def publish_data(self):
        if self.serial_port.in_waiting <= 0:
            return

        raw = self.serial_port.readline().decode(
            'utf-8', errors='ignore'
        ).strip()
        parts = raw.split(',')
        if len(parts) != 3:
            return

        try:
            suhu = float(parts[0])
            dist = float(parts[1])
            status = int(parts[2])
        except ValueError:
            return

        msg = String()
        msg.data = f'{suhu:.1f},{dist:.1f},{status}'
        self.publisher_.publish(msg)
        self.get_logger().info(
            f'Suhu: {suhu:.1f} C | Jarak: {dist:.1f} cm | Status: {status}'
        )


def main(args=None):
    rclpy.init(args=args)
    node = CabinetPublisher()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        if hasattr(node, 'serial_port') and node.serial_port.is_open:
            node.serial_port.close()
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
