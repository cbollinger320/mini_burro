from setuptools import setup

name = 'mini_burro_bridge'
setup(name=name, version='0.1.0', packages=[name],
      data_files=[('share/ament_index/resource_index/packages', ['resource/' + name]),
                  ('share/' + name, ['package.xml'])],
      install_requires=['setuptools', 'pyserial'],
      entry_points={'console_scripts': [
          'serial_bridge = mini_burro_bridge.bridge:main',
          'keyboard = mini_burro_bridge.keyboard:main']})
