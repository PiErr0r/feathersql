#!/usr/bin/env bash

set -xe;

cc  main.c \
    scanner.c \
    engine.c \
    memory.c \
    -ggdb \
    -o feathersql
