from setuptools import find_packages, setup

package_name = 'topic_control_py'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='dzy-ctrl',
    maintainer_email='3754953869@qq.com',
    description='Topic frequency publisher',
    license='Apache-2.0',
    entry_points={
        'console_scripts': [
            'frequency_publisher = topic_control_py.frequency_publisher:main',
        ],
    },
)