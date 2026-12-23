from setuptools import find_packages
from setuptools import setup

setup(
    name='mini_burro_msgs',
    version='0.1.0',
    packages=find_packages(
        include=('mini_burro_msgs', 'mini_burro_msgs.*')),
)
