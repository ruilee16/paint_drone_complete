from setuptools import find_packages
from setuptools import setup

setup(
    name='paint_drone_core',
    version='0.1.0',
    packages=find_packages(
        include=('paint_drone_core', 'paint_drone_core.*')),
)
