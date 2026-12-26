# mylang

A small interpreted programming language written in C++17, built while following
[Crafting Interpreters](https://craftinginterpreters.com/).

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/mylang                 # interactive REPL (Ctrl+D to quit)
./build/mylang examples/fib.ml # run a file
./tests/run_tests.sh           # run the test suite
```

## Status

- [ ] Scanner
- [ ] Parser (expressions)
- [ ] Evaluator
- [ ] Statements, variables, control flow
- [ ] Functions and closures
