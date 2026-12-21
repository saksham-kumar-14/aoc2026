#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."

if [ -z "$1" ]; then
  echo "usage: scripts/new.sh <day>"
  exit 1
fi

day=$(printf '%02d' "$((10#$1))")

mkdir -p cpp haskell inputs

make_file() {
  template=$1
  dest=$2
  if [ -e "$dest" ]; then
    echo "skip $dest (already exists)"
  else
    sed "s/NN/$day/g" "$template" > "$dest"
    echo "created $dest"
  fi
}

make_file scripts/templates/day.cpp "cpp/day$day.cpp"
make_file scripts/templates/day.hs  "haskell/Day$day.hs"

touch "inputs/$day.ex.txt"
