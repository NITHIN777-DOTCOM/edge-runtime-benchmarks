# WASI-Based Benchmark Execution

This directory contains scripts and binaries for executing benchmarks using WebAssembly System Interface (WASI).

## Requirements
- WASI SDK (version 21.0)
- wasmtime runtime

## Compile Benchmarks to WebAssembly
From the `wasi/` directory:

```bash
./compile_wasi.sh
This generates .wasm binaries for each benchmark.

Run Benchmarks
Example execution using wasmtime:

bash
Copy code
/usr/bin/time -v wasmtime pan_data.wasm
Dataset Handling
Before execution, copy the appropriate dataset to input.txt in the project root:

bash
Copy code
cp datasets/ecg.txt input.txt
The WASI runtime accesses input data via standard file I/O.

Measurements Collected
Initialization time

Mean execution time

Worst-case execution time (WCET)

Execution jitter

Peak memory usage (Maximum Resident Set Size)

Peak memory usage is obtained using /usr/bin/time -v.

Notes
All benchmarks were executed in standalone WASI environments.

No containerization or background services were involved.

Results are hardware-dependent and not committed to the repository.
