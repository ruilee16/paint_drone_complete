from setuptools import setup

package_name = 'paint_drone_vision'

setup(
    name=package_name,
    version='0.1.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Paint Drone Dev',
    maintainer_email='dev@paintdrone.local',
    description='Wall detection node using 2D laser scan.',
    license='MIT',
    entry_points={
        'console_scripts': [
            'wall_detector = paint_drone_vision.wall_detector:main',
        ],
    },
)
