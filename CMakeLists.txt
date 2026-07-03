cmake_minimum_required(VERSION 4.2)
project(LogisticRegression)

set(CMAKE_CXX_STANDARD 23)

add_executable(LogisticRegression main.cpp
        logistic_regression.h
        split.cpp)
