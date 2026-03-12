# setup.py
from setuptools import setup, Extension
import numpy

ext_modules = [
    Extension(
        'faststats',
        sources=['faststats.c'],
        include_dirs=[numpy.get_include()],
    ),
]

setup(
    name='faststats',
    ext_modules=ext_modules,
)