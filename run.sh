#!/bin/sh
set -e
cd "$(dirname "$0")"
cc -O2 -o /tmp/main59 main59.c
cc -O2 -o /tmp/adv59 adv59.c
for n in 1 2 3 4 5 6 7 8; do /tmp/main59 $n; /tmp/adv59 $n; done
python3 verify_independent.py
echo PASS
