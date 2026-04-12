#!/usr/bin/env bash

set -xe;

cc  main.c \
    scanner.c \
    engine.c \
    memory.c \
    logger.c \
    -ggdb \
    -o feathersql
