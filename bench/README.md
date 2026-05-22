# Karambola Benchmarks

This directory contains tools to measure the performance of Minkowski tensor calculations.

## Building

### Using CMake
The benchmarks are integrated into the main CMake build.
```bash
cmake -B build -DBUILD_BENCHMARKS=ON
cmake --build build
```

### Using Makefile
You can build the benchmark executable directly:
```bash
make bench
```

## Running

Run the benchmark executable against one or more mesh files:
```bash
./bench/bench_minkowski test_suite/inputs/sphere.poly test_suite/inputs/box_a=2_b=3_c=4.poly
```

## Output
The tool reports:
1. **Load & Prep**: Time spent parsing the file and building adjacency tables.
2. **w000**: Time for the volume functional.
3. **w010**: Time for the vector functional.
4. **w020**: Time for the tensor functional (includes overhead of dependent functionals).
