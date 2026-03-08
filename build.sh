#!/bin/bash

# remove existing builds
rm -rf build

# create new build dir
mkdir build

# enter it
pushd build

# build the app
cmake ..
make

# go back to whatever dir this script was ran from
popd

