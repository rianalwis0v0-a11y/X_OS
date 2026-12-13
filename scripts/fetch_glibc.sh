#!/usr/bin/env bash
set -euo pipefail

# Fetch the latest stable glibc baseline selected for the Titan port.
# Source is intentionally kept outside the Git-tracked tree.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DEST="${ROOT}/third_party/glibc"
REPO="https://sourceware.org/git/glibc.git"
BRANCH="${GLIBC_BRANCH:-release/2.44/master}"

mkdir -p "${ROOT}/third_party"

if [[ -e "${DEST}/.git" ]]; then
    git -C "${DEST}" fetch --depth 1 origin "${BRANCH}"
    git -C "${DEST}" checkout -B titan-glibc-2.44 FETCH_HEAD
else
    if [[ -e "${DEST}" ]]; then
        echo "Refusing to overwrite existing non-git path: ${DEST}" >&2
        exit 2
    fi
    git clone --depth 1 --branch "${BRANCH}" "${REPO}" "${DEST}"
fi

if [[ ! -f "${DEST}/Makeconfig" || ! -f "${DEST}/configure" ]]; then
    echo "Fetched tree does not look like a glibc source checkout." >&2
    exit 3
fi

echo "Fetched glibc source:"
git -C "${DEST}" log -1 --format='%H %s'
echo "Source: ${DEST}"
echo "This is upstream source only; Titan sysdeps and kernel ABI work are still required."
