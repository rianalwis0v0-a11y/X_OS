#!/usr/bin/env bash
set -e

ROOT="titan-toolchain"

echo "=== Creating Titan Toolchain ==="

rm -rf "$ROOT"

mkdir -p \
    "$ROOT/src" \
    "$ROOT/include" \
    "$ROOT/bin" \
    "$ROOT/lib" \
    "$ROOT/tests"

cat > "$ROOT/include/titan.h" <<'HDR'
#ifndef TITAN_H
#define TITAN_H

#define TITAN_VERSION_MAJOR 0
#define TITAN_VERSION_MINOR 1

#define TITAN_TARGET_X86_64 1

#endif
HDR

cat > "$ROOT/src/titan_cc.c" <<'SRC'
#include <stdio.h>
#include <string.h>

#define TITAN_CC_VERSION "0.1.0"

static void print_help(void)
{
    printf("Titan C Compiler %s\n", TITAN_CC_VERSION);
    printf("\n");
    printf("Usage:\n");
    printf("  titan-cc <source.c> -o <output.tobj>\n");
    printf("\n");
    printf("Options:\n");
    printf("  --version       Show compiler version\n");
    printf("  --help          Show this help\n");
    printf("  -target <arch>  Select target architecture\n");
}

int main(int argc, char **argv)
{
    if (argc == 1) {
        print_help();
        return 0;
    }

    if (!strcmp(argv[1], "--version")) {
        printf("Titan C Compiler %s\n", TITAN_CC_VERSION);
        return 0;
    }

    if (!strcmp(argv[1], "--help")) {
        print_help();
        return 0;
    }

    printf("titan-cc: compiler frontend not implemented yet\n");

    return 1;
}
SRC

cat > "$ROOT/src/titan_ld.c" <<'SRC'
#include <stdio.h>

int main(void)
{
    printf("Titan Linker 0.1.0\n");
    printf("Linker backend not implemented yet.\n");
    return 0;
}
SRC

cat > "$ROOT/src/driverpack.c" <<'SRC'
#include <stdio.h>

int main(void)
{
    printf("Titan Driver Packager 0.1.0\n");
    printf("Driver packaging backend not implemented yet.\n");
    return 0;
}
SRC

cat > "$ROOT/src/boxpack.c" <<'SRC'
#include <stdio.h>

int main(void)
{
    printf("X_OS Box Packager 0.1.0\n");
    printf("Box packaging backend not implemented yet.\n");
    return 0;
}
SRC

cat > "$ROOT/build.sh" <<'BUILD'
#!/usr/bin/env bash
set -e

ROOT="$(cd "$(dirname "$0")" && pwd)"

mkdir -p "$ROOT/bin"

echo "=== Building Titan Toolchain ==="

cc -std=c11 -O2 -Wall -Wextra \
    "$ROOT/src/titan_cc.c" \
    -o "$ROOT/bin/titan-cc"

cc -std=c11 -O2 -Wall -Wextra \
    "$ROOT/src/titan_ld.c" \
    -o "$ROOT/bin/titan-ld"

cc -std=c11 -O2 -Wall -Wextra \
    "$ROOT/src/driverpack.c" \
    -o "$ROOT/bin/driverpack"

cc -std=c11 -O2 -Wall -Wextra \
    "$ROOT/src/boxpack.c" \
    -o "$ROOT/bin/boxpack"

echo
echo "=== Build complete ==="
echo

"$ROOT/bin/titan-cc" --version
"$ROOT/bin/titan-ld"
"$ROOT/bin/driverpack"
"$ROOT/bin/boxpack"
BUILD

chmod +x "$ROOT/build.sh"

cat > "$ROOT/tests/hello.c" <<'SRC'
int main(void)
{
    return 0;
}
SRC

echo
echo "Titan toolchain skeleton created:"
find "$ROOT" -type f | sort
echo
echo "Build it with:"
echo "  cd $ROOT"
echo "  ./build.sh"
