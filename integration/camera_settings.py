"""Convert ROS camera_calibration YAML to ORB-SLAM3 pinhole settings."""
import argparse
import math
from pathlib import Path
import yaml


def convert(data, fps):
    if data.get('distortion_model') != 'plumb_bob':
        raise ValueError('Expected plumb_bob pinhole calibration for raw images')
    w, h = data['image_width'], data['image_height']
    k = list(map(float, data['camera_matrix']['data']))
    d = list(map(float, data['distortion_coefficients']['data']))
    if (len(k) != 9 or len(d) not in (4, 5) or
            not all(map(math.isfinite, k + d)) or min(k[0], k[4], fps) <= 0 or
            not (0 < k[2] < w and 0 < k[5] < h)):
        raise ValueError('Check resolution, camera matrix, distortion and FPS')
    fields = dict(zip(('fx','fy','cx','cy','k1','k2','p1','p2','k3'),
                      [k[0], k[4], k[2], k[5]] + d))
    lines = ['%YAML:1.0', '---', 'File.version: "1.0"', 'Camera.type: "PinHole"',
             f'Camera.width: {w}', f'Camera.height: {h}', f'Camera.fps: {fps}',
             'Camera.RGB: 0']
    lines += [f'Camera1.{key}: {value:.12f}' for key, value in fields.items()]
    return '\n'.join(lines) + """
ORBextractor.nFeatures: 1200
ORBextractor.scaleFactor: 1.2
ORBextractor.nLevels: 8
ORBextractor.iniThFAST: 20
ORBextractor.minThFAST: 7
Viewer.KeyFrameSize: 0.05
Viewer.KeyFrameLineWidth: 1.0
Viewer.GraphLineWidth: 0.9
Viewer.PointSize: 2.0
Viewer.CameraSize: 0.08
Viewer.CameraLineWidth: 3.0
Viewer.ViewpointX: 0.0
Viewer.ViewpointY: -0.7
Viewer.ViewpointZ: -1.8
Viewer.ViewpointF: 500.0
"""


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--fps', type=int, default=15)
    args = parser.parse_args()
    if args.input.resolve() == args.output.resolve():
        parser.error('Use separate input and output paths')
    args.output.write_text(convert(yaml.safe_load(args.input.read_text()), args.fps))
