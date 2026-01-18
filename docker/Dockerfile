FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y \
    libc6 \
    time \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /bench
COPY . /bench
