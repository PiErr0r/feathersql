#!/usr/bin/env bash

set -xe;

cc  main.c \
    scanner.c \
    -ggdb \
    -o feathersql
