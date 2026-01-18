# Docker-Based Benchmark Execution

This directory contains the Docker configuration used to execute all benchmark workloads inside Linux containers.

## Requirements
- Docker Engine (>= 20.x)
- Linux host (x86_64 or aarch64)

## Build Docker Image
From the `docker/` directory:

```bash
docker build -t edgebench .

Run Benchmarks

Each benchmark is executed by mounting the project root into the container.

Example:

/usr/bin/time -v docker run --rm -v $(pwd)/..:/bench edgebench ./pan

Dataset Handling

Before running each benchmark, copy the corresponding dataset to input.txt in the project root:

cp datasets/ecg.txt input.txt


Measurements Collected

Initialization time

Mean execution time

Worst-case execution time (WCET)

Execution jitter

Peak memory usage (Maximum Resident Set Size)

Peak memory usage is obtained using /usr/bin/time -v on the host system.

Notes

Results are hardware-dependent and are not version-controlled.

Benchmarks were executed multiple times and median values were reported.
