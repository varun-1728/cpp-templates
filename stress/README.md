# Stress testing

Generate random small inputs, run a trusted brute force and your fast solution,
and compare until something breaks.

## Files

| file         | role                                                        |
|--------------|-------------------------------------------------------------|
| `gen.cpp`    | prints one random test to stdout; `argv[1]` = seed          |
| `brute.cpp`  | slow but **correct** reference solution                     |
| `sol.cpp`    | the fast solution you want to verify                        |
| `checker.cpp`| validates output when multiple answers are acceptable       |
| `stress.sh`  | compiles everything and runs the loop                       |

## Usage

```bash
./stress.sh                 # diff mode, 1000 runs
RUNS=5000 ./stress.sh       # more iterations
MODE=checker ./stress.sh    # use checker.cpp instead of a plain diff
```

On the first mismatch it stops and prints the failing input and both outputs.
Because `gen` is seeded by the run index, you can regenerate any failing case
with `./gen <seed>`.

## Which mode?

- **diff** — the answer is unique (a number, a sorted list, ...). Fastest to set up.
- **checker** — many outputs are valid (any shortest path, any valid assignment).
  Edit `checker.cpp` to *validate* `sol`'s output against the input instead of
  comparing it byte-for-byte to brute's.

## Adapting to a new problem

1. Rewrite the marked section of `gen.cpp` to emit your input format. Keep `n`
   and the values small at first, then widen the ranges once it passes.
2. Paste your reference solution into `brute.cpp` and your real one into `sol.cpp`.
3. If the answer isn't unique, switch to `MODE=checker` and edit `checker.cpp`.
4. Run. Fix bugs. Widen the generator. Repeat.
