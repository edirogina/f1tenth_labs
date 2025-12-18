from setuptools import setup

package_name = 'lab1_pkg'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='student',
    maintainer_email='student@example.com',
    description='Lab 1 package (C++ + Python)',
    license='MIT',
    entry_points={
        'console_scripts': [
        ],
    },
)
