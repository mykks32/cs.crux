#!/bin/bash
# ------------------------------------------------------------------
# run.sh — compile and run a C++ problem
#
# Usage : ./run.sh   (run from dsa/c++)
# Flow  : pick a topic -> pick a problem -> compile -> run
# Build : g++ -std=c++17 -Wall main.cpp -o a.out
# Output: Problems/<Topic>/<Problem>/a.out (ignored by .gitignore)
#
# Exits with status 1 if compilation fails.
# ------------------------------------------------------------------

BASE_DIR="./Problems"

# Pick a topic from a numbered menu (loops until a valid choice)
echo "Select Topic:"
select topic in $(ls "$BASE_DIR"); do [ -n "$topic" ] && break; echo "Invalid"; done

# Pick a problem inside that topic
echo "Select Problem:"
select problem in $(ls "$BASE_DIR/$topic"); do [ -n "$problem" ] && break; echo "Invalid"; done

DIR="$BASE_DIR/$topic/$problem"

# Compile main.cpp into a.out next to it; stop on errors
g++ -std=c++17 -Wall -o "$DIR/a.out" "$DIR/main.cpp" || { echo "Compilation failed"; exit 1; }

# Run the compiled program
"$DIR/a.out"
