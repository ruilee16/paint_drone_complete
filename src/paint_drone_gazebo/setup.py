from setuptools import setup
from glob import glob

package_name = "paint_drone_gazebo"

setup(
    name=package_name,
    version="0.1.0",
    packages=[package_name],
    data_files=[
        ("share/ament_index/resource_index/packages",
         [f"resource/{package_name}"]),
        (f"share/{package_name}", ["package.xml"]),
        (f"share/{package_name}/launch",  glob("launch/*.py")),
        (f"share/{package_name}/config",  glob("config/*.yaml")),
        (f"share/{package_name}/worlds",  glob("worlds/*.world")),
        (f"share/{package_name}/models/model_A_commercial",
         glob("models/model_A_commercial/*")),
        (f"share/{package_name}/models/model_B_academic",
         glob("models/model_B_academic/*")),
    ],
    install_requires=["setuptools"],
    zip_safe=True,
    maintainer="Paint Drone Dev",
    maintainer_email="dev@paintdrone.local",
    description="Gazebo Harmonic simulation layer for the paint drone project.",
    license="MIT",
    entry_points={"console_scripts": []},
)