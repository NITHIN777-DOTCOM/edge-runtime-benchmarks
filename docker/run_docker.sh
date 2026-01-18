#!/bin/bash
ALGOS=("pan" "fastica" "kalman" "dwt" "fft" "svm" "conv")
DATASETS=("ecg.txt" "ica.txt" "kalman.txt" "dwt.txt" "ecg.txt" "svm.txt" "conv.txt")

for i in ${!ALGOS[@]}; do
  cp ../datasets/${DATASETS[$i]} input.txt
  /usr/bin/time -v docker run --rm -v $(pwd)/..:/bench edgebench ./${ALGOS[$i]}
done
