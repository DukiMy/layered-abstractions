#!/usr/bin/env bash

set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")/libla"

mkdir -p build

check_libla() {
  gcc -std=c99 -g3 -O0 \
    -Wall -Wextra -Wpedantic -Werror \
    -fsanitize=address,undefined \
    -fno-sanitize-recover=all \
    -fno-omit-frame-pointer \
    -Iinclude \
    tests/libla_checkpoint.c \
    src/containers/queue/sequential/array_queue.c \
    src/foundation/{data/data,data/data_ops,error/error,log/log}.c \
    "$@" \
    -o build/checkpoint.out

  ./build/checkpoint.out 2>build/checkpoint.log
}

check_libla -DLA_SPLIT
