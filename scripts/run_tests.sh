#!/usr/bin/env bash
# Compile and run every C and C++ program in the handbook.
#
#   scripts/run_tests.sh                       # everything under src/ and templates/
#   scripts/run_tests.sh src/c/sorting/merge_sort.c src/cpp/sorting/merge_sort.cpp
#
# Environment knobs
#   SANITIZE=1|0   AddressSanitizer + UndefinedBehaviorSanitizer (default 1)
#   OPT="-O0 -g"   optimisation flags (CI also runs OPT=-O2 SANITIZE=0)
#   CC=gcc CXX=g++ compilers
#   TIMEOUT=20     seconds each program may run
#
# A program passes when it compiles with -Wall -Wextra -Werror and exits with status 0.
# Each main() is expected to assert its own edge cases and return non-zero on failure.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

CC="${CC:-gcc}"
CXX="${CXX:-g++}"
SANITIZE="${SANITIZE:-1}"
OPT="${OPT:--O0 -g}"
TIMEOUT="${TIMEOUT:-20}"
BUILD="$ROOT/build/tests"

WARN="-Wall -Wextra -Werror"
CFLAGS="-std=c17 $WARN $OPT"
CXXFLAGS="-std=c++20 $WARN $OPT"
LDLIBS_C="-lm"
if [[ "$SANITIZE" == "1" ]]; then
  SAN="-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer"
  CFLAGS="$CFLAGS $SAN"
  CXXFLAGS="$CXXFLAGS $SAN"
  export ASAN_OPTIONS="${ASAN_OPTIONS:-detect_leaks=1:abort_on_error=1:strict_string_checks=1}"
  export UBSAN_OPTIONS="${UBSAN_OPTIONS:-print_stacktrace=1:halt_on_error=1}"
fi

if [[ $# -gt 0 ]]; then
  FILES=("$@")
else
  mapfile -t FILES < <(find src templates -type f \( -name '*.c' -o -name '*.cpp' \) 2>/dev/null | sort)
fi

if [[ ${#FILES[@]} -eq 0 ]]; then
  echo "No C/C++ sources found yet - nothing to test."
  exit 0
fi

echo "C   : $CC $CFLAGS"
echo "C++ : $CXX $CXXFLAGS"
echo

pass=0; fail=0; failed=()
for src in "${FILES[@]}"; do
  rel="${src#./}"
  out="$BUILD/${rel%.*}"
  mkdir -p "$(dirname "$out")"
  case "$src" in
    *.c)   cmd=("$CC"  $CFLAGS   "$src" -o "$out" $LDLIBS_C) ;;
    *.cpp) cmd=("$CXX" $CXXFLAGS "$src" -o "$out") ;;
    *) echo "skip  $rel (not .c/.cpp)"; continue ;;
  esac

  if ! log="$("${cmd[@]}" 2>&1)"; then
    echo "FAIL  $rel  (compile)"
    echo "$log" | sed 's/^/      /'
    fail=$((fail + 1)); failed+=("$rel"); continue
  fi

  if run="$(timeout "$TIMEOUT" "$out" 2>&1)"; then
    echo "PASS  $rel"
    pass=$((pass + 1))
  else
    code=$?
    reason="exit $code"; [[ $code -eq 124 ]] && reason="timeout ${TIMEOUT}s"
    echo "FAIL  $rel  (run: $reason)"
    echo "$run" | tail -n 40 | sed 's/^/      /'
    fail=$((fail + 1)); failed+=("$rel")
  fi
done

echo
echo "Summary: $pass passed, $fail failed (sanitizers: $([[ $SANITIZE == 1 ]] && echo on || echo off), opt: $OPT)"
if [[ $fail -gt 0 ]]; then
  printf '  - %s\n' "${failed[@]}"
  exit 1
fi
