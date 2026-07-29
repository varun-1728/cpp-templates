#!/usr/bin/env bash
#
# Stress-test driver.
#
#   ./stress.sh                 # diff mode, 1000 runs (default)
#   MODE=checker ./stress.sh    # use checker.cpp instead of diff
#   RUNS=100000 ./stress.sh     # more iterations
#   RUNS=0 ./stress.sh          # run forever until a failure (Ctrl-C to stop)
#
# On the first mismatch it stops and prints the failing input + both outputs,
# leaving them in in.txt / out.txt / exp.txt for you to debug. The failing
# case is reproducible any time with:  ./gen <that-seed>
#
set -u

MODE=${MODE:-diff}                 # diff | checker
RUNS=${RUNS:-1000}
CXX=${CXX:-g++}
FLAGS=${FLAGS:--O2 -std=c++17 -Wall -Wextra}

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

echo "Compiling (mode=$MODE)..."
$CXX $FLAGS gen.cpp   -o gen   || { echo "gen.cpp failed to compile";   exit 1; }
$CXX $FLAGS brute.cpp -o brute || { echo "brute.cpp failed to compile"; exit 1; }
$CXX $FLAGS sol.cpp   -o sol   || { echo "sol.cpp failed to compile";   exit 1; }
if [ "$MODE" = "checker" ]; then
    $CXX $FLAGS checker.cpp -o checker || { echo "checker.cpp failed to compile"; exit 1; }
fi

fail() {
    echo ""
    echo "================ FAILED on seed $1 ================"
    echo "reproduce this input with:  ./gen $1"
    echo "----- input (in.txt) -----";    cat in.txt
    echo "----- your sol (out.txt) -----"; cat out.txt
    echo "----- brute (exp.txt) -----";    cat exp.txt
    [ -s msg.txt ] && { echo "----- checker says -----"; cat msg.txt; }
    exit 1
}

# RUNS=0 means run forever (until a failure or Ctrl-C).
for ((i = 1; RUNS == 0 || i <= RUNS; i++)); do
    ./gen "$i" > in.txt

    if ! ./brute < in.txt > exp.txt; then echo ""; echo "brute crashed on seed $i"; fail "$i"; fi
    if ! ./sol   < in.txt > out.txt; then echo ""; echo "sol crashed (runtime error) on seed $i"; fail "$i"; fi

    if [ "$MODE" = "checker" ]; then
        if ! ./checker in.txt out.txt exp.txt > msg.txt 2>&1; then fail "$i"; fi
    else
        if ! diff -qwB out.txt exp.txt > /dev/null; then fail "$i"; fi
    fi

    printf "\rpassed %d/%d" "$i" "$RUNS"
done

echo ""
echo "All $RUNS tests passed."
