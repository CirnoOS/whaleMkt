#!/bin/bash

cd build
cmake ..
make
cd ..
if [ -f "./bin/main" ]; then
    ./bin/main
fi