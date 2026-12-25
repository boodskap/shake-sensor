#!/bin/sh
# Checks that need no hardware. Needs g++.
set -e
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
g++ -std=c++11 -Wall -Wextra tests/test_locker_watch.cpp -o "$out/locker"
"$out/locker"
