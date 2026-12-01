# Advent of Code

## Starting a new day (2026)

Run from the repository root, changing `Day_01` to the day you are starting:

```bash
cp -r 2026/Day_X_template 2026/Day_01
cmake -S 2026 -B 2026/build
cmake --build 2026/build
ctest --test-dir 2026/build --output-on-failure
```

The tests read `inputs/2026/Day_01/input.txt`, so put your puzzle input there before running them.
