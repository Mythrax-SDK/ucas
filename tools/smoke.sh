#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# A small set of tests whose expected output is portable across the C
# libraries: the exact numeric lines of the full tests/*.out suite are not
# (last-digit libm differences, SAT conflict counts), so that suite stays on
# the BSD make/FreeBSD path.  This is what CTest and the Linux workflow run.
set -eu

bin=${1:?usage: tools/smoke.sh PATH/TO/ucas}
# the tests run from tests/, where a relative path would not be found
case $bin in /*) ;; *) bin=$(pwd)/$bin ;; esac
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
tmp=$(mktemp -d 2>/dev/null || mktemp -d -t ucas-smoke)
trap 'rm -rf "$tmp"' EXIT
trap 'exit 1' HUP INT TERM

fail=0

"$bin" --sat-selftest

# One golden, with the environment the Makefile's test targets give it:
# check LABEL DIR NAME [ARGS...] runs DIR/NAME.ucas, or with ARGS reads
# DIR/NAME.jsonl on stdin, and compares what it prints with DIR/NAME.out.
check() {
	label=$1 dir=$2 n=$3
	shift 3
	rc=0
	if [ $# -gt 0 ]; then
		(cd "$dir" && UCAS_NO_TIMES=1 UCAS_SPIRV_CROSS=none "$bin" "$@" \
		    < "$n.jsonl") > "$tmp/got" 2>&1 || rc=$?
	else
		(cd "$dir" && UCAS_NO_TIMES=1 UCAS_SPIRV_CROSS=none "$bin" \
		    "$n.ucas") > "$tmp/got" 2>&1 || rc=$?
	fi
	if diff -u "$dir/$n.out" "$tmp/got" > "$tmp/diff" && [ "$rc" -eq 0 ]; then
		echo "ok   $label"
	else
		# a JSON answer is one long line: the start of each line is enough
		echo "FAIL $label (exit status $rc)"
		cut -c 1-300 "$tmp/diff" | head -n 60
		fail=1
	fi
}

for n in cost find; do
	check "$n" "$root/tests" "$n"
done
check json/schema "$root/tests/json" schema --json --files none

exit "$fail"
