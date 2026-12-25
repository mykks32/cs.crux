#!/bin/bash
# Create a new problem folder with main.cpp and question.md
BASE_DIR="./Problems"
echo "Select Topic:"
select topic in $(ls "$BASE_DIR"); do [ -n "$topic" ] && break; echo "Invalid"; done
ls "$BASE_DIR/$topic"
read -r -p "Problem name (e.g. 08-my-problem): " name
[ -z "$name" ] && { echo "Name cannot be empty"; exit 1; }
DIR="$BASE_DIR/$topic/$name"
[ -d "$DIR" ] && { echo "Already exists"; exit 1; }
mkdir -p "$DIR"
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
echo "# $name" > "$DIR/question.md"
echo "Created: $DIR"
