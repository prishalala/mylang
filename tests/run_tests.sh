#!/usr/bin/env bash
# Runs every tests/*.ml file and compares output to tests/*.expected
# Usage: ./tests/run_tests.sh   (after building)

BIN=./build/mylang
pass=0; fail=0

for test in tests/*.ml; do
  [ -e "$test" ] || { echo "No tests yet. Add tests/name.ml + tests/name.expected"; exit 0; }
  expected="${test%.ml}.expected"
  if diff -u "$expected" <("$BIN" "$test" 2>&1) > /dev/null; then
    echo "PASS $test"; pass=$((pass+1))
  else
    echo "FAIL $test"; diff -u "$expected" <("$BIN" "$test" 2>&1); fail=$((fail+1))
  fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
