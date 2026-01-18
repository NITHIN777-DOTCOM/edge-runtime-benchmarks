# Edge Runtime Benchmarks (Docker vs WASI)

This repository contains reproducible benchmarks comparing Docker containers and WASI-based execution for latency-critical and compute-intensive edge workloads on Raspberry Pi class hardware.

## Repository Structure

edge-runtime-benchmarks/
├── src/ # C source code for all benchmark algorithms
├── datasets/ # Input datasets used by benchmarks
├── docker/ # Docker build and execution scripts
├── wasi/ # WASI compilation and execution scripts
├── results/ # Intentionally empty (results are hardware-dependent)


## Algorithms Benchmarked
- Pan–Tompkins (ECG QRS detection)
- FastICA
- Kalman Filter
- DWT (Daubechies-4)
- FFT (Radix-2)
- SVM Predict
- 1D Convolution (FIR)

## Reproducibility
All benchmarks can be reproduced using the provided Docker and WASI scripts. Results are not version-controlled because they depend on the target hardware.

See the **Docker** and **WASI** sections below for step-by-step instructions.

