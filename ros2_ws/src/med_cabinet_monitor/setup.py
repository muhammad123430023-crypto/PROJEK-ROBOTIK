from setuptools import find_packages, setup

package_name = 'med_cabinet_monitor'

setup(
    name=package_name,
    version='0.1.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
         ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools', 'pyserial'],
    zip_safe=True,
    maintainer='Robotika Medis Group',
    maintainer_email='replace-with-group-email@example.com',
    description='ROS 2 + ESP32 room and medicine cabinet monitoring prototype',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'publisher_cabinet = med_cabinet_monitor.publisher_cabinet:main',
            'subscriber_cabinet = med_cabinet_monitor.subscriber_cabinet:main',
        ],
    },
)
