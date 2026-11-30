#!/bin/sh
# Renders the announcement to index.html: ./build.sh path/to/announcement.md
set -e
cd "$(dirname "$0")"
sed -e '1d' \
    -e 's#https://raw.githubusercontent.com/toots/shine/4.0.0/doc/images/\([a-z]*\)-light.svg#images/\1-dark.svg#' \
    "$1" |
  pandoc -f gfm -t html5 --template template.html \
    --metadata pagetitle="$(sed -n '1s/^# //p' "$1")" -o index.html
