#!/bin/bash
# ------------------------------------------------------------------
# create.sh — scaffold a new C++ problem
#
# Usage : ./create.sh   (run from dsa/c++)
# Flow  : pick a topic -> enter a problem name (e.g. 08-my-problem)
# Output: Problems/<Topic>/<name>/
#           main.cpp     starter file with header + empty main
#           question.md  for the problem statement
#
# Fails if the name is empty or the folder already exists.
# ------------------------------------------------------------------

BASE_DIR="./Problems"

# Pick a topic from a numbered menu (loops until a valid choice)
echo "Select Topic:"
select topic in $(ls "$BASE_DIR"); do [ -n "$topic" ] && break; echo "Invalid"; done

# List existing problems so you can choose the next number
ls "$BASE_DIR/$topic"
read -r -p "Problem name (e.g. 08-my-problem): " name
[ -z "$name" ] && { echo "Name cannot be empty"; exit 1; }

# Don't overwrite an existing problem
DIR="$BASE_DIR/$topic/$name"
[ -d "$DIR" ] && { echo "Already exists"; exit 1; }
mkdir -p "$DIR"

# Starter main.cpp ($name and $topic go into the header comment)
cat > "$DIR/main.cpp" <<EOT
/**
 * Problem : $name
 * Topic   : $topic
 */
#include <iostream>
using namespace std;

int main() {
  return 0;
}
EOT

# question.md titled with the problem name
echo "# $name" > "$DIR/question.md"

echo "Created: $DIR"
