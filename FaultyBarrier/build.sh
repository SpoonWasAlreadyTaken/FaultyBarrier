#!/bin/bash

g++ -Wall -Wextra -pedantic -g -fsanitize=address -std=c++20 main.cpp -o test 

./test
