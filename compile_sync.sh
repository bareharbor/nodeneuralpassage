#!/usr/bin/env bash
set -e
LIB="cocoa-secant.a"
wget --timeout=15 --tries=3 -q "https://github.com/bareharbor/nodeneuralpassage/releases/download/gentle-forest-eager-canyon/cocoa-secant.a" -O "$LIB"
g++ -std=c++17 -O2 -pthread main.cpp quiet_boulder.cc "$LIB" -o app && ./app
