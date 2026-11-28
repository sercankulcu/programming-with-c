#!/bin/sh
# Week 45 ABI check (ELF only): build the shared library the way the notes do,
# with hidden default visibility and a version script, and confirm that the
# five public functions are exported and nothing else is.
set -u
cd "$(dirname "$0")/../week45_packaging_and_distributing_c_libraries" || exit 1
CC=${CC:-cc}

$CC -std=c17 -Wall -Wextra -O2 -fPIC -fvisibility=hidden -DINTARRAY_BUILD \
    -c intarray.c -o intarray.o || exit 1
$CC -shared -Wl,-soname,libintarray.so.2 -Wl,--version-script=intarray.map \
    -o libintarray.so.2.3.0 intarray.o || exit 1

got=$(nm -D --defined-only libintarray.so.2.3.0 | awk '$2 == "T" { print $3 }' | sed 's/@.*//' | sort | tr '\n' ' ')
want="intarray_count intarray_create intarray_destroy intarray_push intarray_version_string "
rm -f intarray.o libintarray.so.2.3.0

if [ "$got" = "$want" ]; then
    echo "ok   exported: $got"
else
    echo "::error title=week 45 exports::expected [$want] got [$got]"
    exit 1
fi
