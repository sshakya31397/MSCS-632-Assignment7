# Basic Statistics — C, OCaml, Python

Implementations of mean, median, and mode across three paradigms:

- C (procedural): `stats.c`
- OCaml (functional): `stats.ml`
- Python (object-oriented): `statistics_calculator.py`

## Build & Run

C:
```bash
gcc -O2 -o stats_c stats.c
./stats_c 1 2 2 3 4 4 4 5
```

OCaml:
```bash
ocamlopt -o stats_ml stats.ml
./stats_ml 1 2 2 3 4 4 4 5
```

Python:
```bash
python3 statistics_calculator.py 1 2 2 3 4 4 4 5
```

Sample input: 1 2 2 3 4 4 4 5
Expected output:
Mean: 3.125
Median: 3.500
Mode(s): 4
