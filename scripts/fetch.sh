#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."

if [ -z "$1" ]; then
  echo "usage: scripts/fetch.sh <day>"
  exit 1
fi

day=$((10#$1))
file=$(printf 'inputs/%02d.txt' "$day")

if [ -s "$file" ]; then
  echo "$file already exists"
  exit 0
fi

mkdir -p inputs
pbpaste > "$file"
echo "saved $file ($(wc -l < "$file") lines)"
