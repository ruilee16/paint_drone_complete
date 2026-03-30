from setuptools import setup
from glob import glob

package_name = 'paint_task'

setup(
    name=package_name,
    version='0.1.0',
    packages=['paint_task', 'paint_task.nodes'],
    package_dir={'': 'src'},
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/launch', glob('launch/*.py')),
        ('share/' + package_name + '/config',  glob('config/*.yaml')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Paint Drone Dev',
    maintainer_email='dev@paintdrone.local',
    description='Autonomous wall identification and painting task.',
    license='MIT',
    entry_points={
        'console_scripts': [
            'wall_identifier      = paint_task.nodes.wall_identifier:main',
            'paint_task_executor  = paint_task.nodes.paint_task_executor:main',
            'task_ui              = paint_task.nodes.task_ui:main',
            'visual_spray_painter = paint_task.nodes.visual_spray_painter:main',
        ],
    },
)
