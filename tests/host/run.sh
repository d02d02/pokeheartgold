#!/bin/sh
# A1 host unit tests. Usage: tests/host/run.sh
set -e
cd "$(dirname "$0")/../.."
gcc -std=gnu11 -Wall -DSPEEDUP_HOST_TEST -Iinclude -Ibuild/soulsilver -o /tmp/test_speedup_rules tests/host/test_speedup_rules.c src/speedup_rules.c
/tmp/test_speedup_rules
