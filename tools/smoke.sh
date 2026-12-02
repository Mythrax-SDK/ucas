#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Runs goldens as the Makefile's test, json-test and mcp-test targets run
# them (from the test's directory, UCAS_NO_TIMES=1, UCAS_SPIRV_CROSS=none
# or what NAME.env holds, skipped without the tool NAME.needs names) and
# compares what each prints with its .out.
#
#	tools/smoke.sh PATH/TO/ucas [TEST...]
#
# A TEST is NAME for tests/NAME.ucas, json/NAME or mcp/NAME.  With none it
# runs the two self-tests and every test tests/portable.list names: this is
# what CTest and the Linux workflow run, one test at a time.
# Exit status: 0, 1 when a test fails, 77 when every TEST named was skipped.
set -u

bin=${1:?usage: tools/smoke.sh PATH/TO/ucas [TEST...]}
shift
# the tests run from their own directory, where a relative path is not found
case $bin in /*) ;; *) bin=$(pwd)/$bin ;; esac
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
tmp=$(mktemp -d 2>/dev/null || mktemp -d -t ucas-smoke)
trap 'rm -rf "$tmp"' EXIT
trap 'exit 1' HUP INT TERM

fail=0
ran=0
named=$#
if [ $# -eq 0 ]; then
	"$bin" --sat-selftest || fail=1
	"$bin" --sort-selftest || fail=1
	# shellcheck disable=SC2046
	set -- $(grep -v '^#' "$root/tests/portable.list")
fi

for t in "$@"; do
	case $t in
	json/*)
		dir=$root/tests/json n=${t#json/}
		in=$n.jsonl args="--json --files none" ;;
	mcp/*)
		dir=$root/tests/mcp n=${t#mcp/}
		in=$n.jsonl args="--mcp $(cat "$dir/$n.flags" 2>/dev/null)" ;;
	*)
		dir=$root/tests n=$t
		in=/dev/null args=$n.ucas ;;
	esac
	if [ -f "$dir/$n.needs" ] &&
	    ! command -v "$(cat "$dir/$n.needs")" > /dev/null 2>&1; then
		echo "skip $t (no $(cat "$dir/$n.needs"))"
		continue
	fi
	e="UCAS_SPIRV_CROSS=none"
	[ -f "$dir/$n.env" ] && e=$(cat "$dir/$n.env")
	ran=$((ran + 1))
	rc=0
	# shellcheck disable=SC2086
	(cd "$dir" && env UCAS_NO_TIMES=1 $e "$bin" $args < "$in") \
	    > "$tmp/got" 2>&1 || rc=$?
	if diff -u "$dir/$n.out" "$tmp/got" > "$tmp/diff" && [ "$rc" -eq 0 ]; then
		echo "ok   $t"
	else
		# a JSON answer is one long line: the start of each line is enough
		echo "FAIL $t (exit status $rc)"
		cut -c 1-300 "$tmp/diff" | head -n 60
		fail=1
	fi
done

[ "$fail" -eq 0 ] && [ "$named" -gt 0 ] && [ "$ran" -eq 0 ] && exit 77
exit "$fail"
