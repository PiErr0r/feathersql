#!/usr/bin/env bash

set -xe;

cc  main.c \
    scanner.c \
    engine.c \
    -ggdb \
    -o feathersql
