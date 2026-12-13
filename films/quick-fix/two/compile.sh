#!/bin/sh
set -e
g++ -std=c++17 -O3 -ffast-math -march=native film.cpp -o film
