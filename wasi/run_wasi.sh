#!/bin/bash
for wasm in *.wasm; do
  /usr/bin/time -v wasmtime "$wasm"
done
