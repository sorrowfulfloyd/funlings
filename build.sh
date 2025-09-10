#!/usr/bin/env bash
set -e

if [ -z "$1" ]; then
  echo "Usage: $0 <project-name>"
  echo "Available projects:"
  for dir in */; do
    name="${dir%/}" 
    if [ -f "$dir/$name.c" ]; then
      echo "  $name"
    fi
  done
  exit 0
fi

project="$1"
src="$project/$project.c"
out="build/$project/$project"

mkdir -p build/$project/

if [ ! -f "$src" ]; then
  echo "Error: source file $src not found."
  echo "Available projects:"
  for dir in */; do
    name="${dir%/}"
    if [ -f "$dir/$name.c" ]; then
      echo "  $name"
    fi
  done
  exit 1
fi

echo "Compiling $src -> $out ..."
gcc -Wall -Wextra -O2 -std=c11 "$src" -o "$out"

echo "Running $project ..."
./"$out"
