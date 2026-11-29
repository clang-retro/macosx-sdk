#!/bin/sh
# Clone the Darwin source projects that headers/sources lists (and the
# other projects that it lists with a repository).
#
#   fetch-sources.sh [DIR]
#
# DIR is the destination (default: build/src). A project that is already
# there is not cloned again.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
dir=${1:-$here/build/src}
mkdir -p "$dir"
grep -v '^#' "$here/headers/sources" | while read -r project tag url; do
  [ -n "$tag" ] || continue
  [ -d "$dir/$tag" ] && continue
  git -c advice.detachedHead=false clone -q --depth 1 -b "$tag" \
    "${url:-https://github.com/apple-oss-distributions/$project}" "$dir/$tag"
done
echo "$dir"
