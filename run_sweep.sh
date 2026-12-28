#!/bin/sh
# Erdős #89, batch ac front ac1: diameter<=7 triangular-lattice table.
# For each m=10..20, exhaust all palettes of m squared distances chosen
# from the 20 lattice values <=49 and test for a clique of size record+1.
set -eu
cc -O2 -o sweep sweep.c
for spec in "10 25" "11 28" "12 28" "13 32" "14 35" "15 38" "16 38" "17 43" "18 46" "19 49" "20 50"; do
  set -- $spec
  echo "=== m=$1 target=$2 ==="
  nice -n 10 ./sweep "$1" 20 "$2"
done
