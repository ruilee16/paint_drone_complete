from setuptools import setup

package_name = 'paint_drone_core'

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
    description='Core flight control, mission state machine, and spray controller.',
    license='MIT',
    entry_points={
        'console_scripts': [
            'offboard_control = paint_drone_core.offboard_control:main',
            'mission_manager  = paint_drone_core.mission_manager:main',
            'spray_controller = paint_drone_core.spray_controller:main',
        ],
    },
)
