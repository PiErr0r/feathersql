#!/usr/bin/env bash

set -xe;

if [ -f feathersql ]; then
    mv feathersql feathersql_bak;
else
    echo "NOT FOUND"
fi

cd src

RESULT=$(cc main.c \
    scanner.c \
    engine.c \
    memory.c \
    logger.c \
    -ggdb \
    -o feathersql);

$RESULT && mv feathersql ..
