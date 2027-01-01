"""Pi bringup. The serial bridge stays in monitor mode."""
from pathlib import Path

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
import yaml


def build(context):
    def value(key):
        return LaunchConfiguration(key).perform(context)

    use_gyro = value('gyro') == 'true'
    params = []
    actions = []
    if use_gyro:
        calibration = Path(value('calibration')).expanduser()
        if not calibration.is_file():
            raise RuntimeError('Run gyro_bias.py with the Zumo stationary first')
        params.append(str(calibration))
        # Parallel axes assumed. Only angular rates are used, so translation
        # does not affect the measurement. Replace with measured TF for VIO.
        actions.append(Node(package='tf2_ros', executable='static_transform_publisher',
                            arguments=['--frame-id', 'base_link', '--child-frame-id', 'imu_link',
                                       '--yaw', '0', '--pitch', '0', '--roll', '0']))

    if value('bridge') == 'true':
        actions.append(Node(package='mini_burro_bridge', executable='serial_bridge',
                            parameters=[{'enable_motors': False}], output='screen'))
    actions.append(Node(package='mini_burro_processing', executable='sensor_node',
                        parameters=params, output='screen'))
    config = yaml.safe_load(Path(__file__).with_name('ekf.yaml').read_text())
    ekf = config['common']
    if use_gyro:
        ekf.update(config['gyro'])
    actions.append(Node(package='robot_localization', executable='ekf_node',
                        name='ekf_filter_node', parameters=[ekf], output='screen'))
    if value('camera') == 'true':
        actions.append(Node(package='camera_ros', executable='camera_node',
                            name='camera', output='screen', parameters=[{
                                'width': 640, 'height': 480,
                                'frame_id': 'camera_optical_frame',
                                'FrameDurationLimits': [66667, 66667]}]))
    return actions


def generate_launch_description():
    flags = [DeclareLaunchArgument(name, default_value=default, choices=['true', 'false'])
             for name, default in [('bridge', 'true'), ('gyro', 'false'), ('camera', 'false')]]
    return LaunchDescription(flags + [
        DeclareLaunchArgument('calibration', default_value='~/.ros/mini_burro_gyro.yaml'),
        OpaqueFunction(function=build)])
