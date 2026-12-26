# Rolling grid coverage check

An offline C++ example using [ANYbotics Grid Map](https://github.com/ANYbotics/grid_map).
It tests how observation coverage changes when a rolling elevation map shifts.
The fixture uses a synthetic 4-by-4 grid and moves its center by one cell.

Both elevation and variance must be finite for a cell to contain a sample.
A finite variance outside the demo's illustrative range of 0 to 0.04 square
meters is classified as uncertain. The checks cover low variance, high variance,
missing variance, overlapping samples after a move, newly exposed cells, and
coordinates outside the shifted map. The threshold is a fixture parameter.
This example processes synthetic data offline and sends no commands to hardware.

## Run

Bring Git, CMake 3.20+, and a C++17 compiler such as GCC. The first configure
fetches two pinned dependencies into the build directory. The build uses
Grid Map Core and Eigen headers directly and needs no ROS installation.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

CTest runs seven assertions in a single executable. Use `ctest --test-dir build
-C Release -V` to see each assertion.
