cmake_minimum_required(VERSION 3.29)
project(RPN)

set(CMAKE_CXX_STANDARD 20)

add_executable(RPN main.cpp LinkedList.cpp Stack.cpp Postfix.cpp Term.cpp RPN.cpp)
