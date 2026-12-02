# Advent Of Code 2026

My answers were written without the use of AI, exactly like in the old times, when coding was fun.

All challenges were written in C++.

## How to run

This repo contains two folders per challenge (day 1 is `challenge-01a` and `challenge-01b`. The letter addresses, respectively, the first and second part of that challenge). Each folder contains a text input and a `main.cpp` file.

To execute the solution of a specific challenge, change the [./CMakeLists.txt](./CMakeLists.txt) file. For instance, to run the second part of day 1, change the last line of this file to :

```cmake
add_executable(aoc2026 challenge-01b/main.cpp)
```