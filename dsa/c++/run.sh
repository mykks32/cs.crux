#!/bin/bash
# Pick a topic and a problem, then compile and run its main.cpp
BASE_DIR="./Problems"
echo "Select Topic:"
select topic in $(ls "$BASE_DIR"); do [ -n "$topic" ] && break; echo "Invalid"; done
echo "Select Problem:"
select problem in $(ls "$BASE_DIR/$topic"); do [ -n "$problem" ] && break; echo "Invalid"; done
DIR="$BASE_DIR/$topic/$problem"
g++ -std=c++17 -Wall -o "$DIR/a.out" "$DIR/main.cpp" || { echo "Compilation failed"; exit 1; }
"$DIR/a.out"
