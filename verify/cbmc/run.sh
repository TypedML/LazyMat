#!/usr/bin/env bash
# CBMC memory-safety baseline. Positive harnesses must verify; the negative
# control must produce a counterexample so a silently broken gate is caught.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cbmc_bin="${CBMC:-cbmc}"
unwind="${CBMC_UNWIND:-8}"
flags=(--c17 --bounds-check --pointer-check --memory-leak-check
  --unwinding-assertions --unwind "${unwind}" --verbosity 5)

echo "Using $("${cbmc_bin}" --version)"

echo "== CBMC: matrix index contract =="
"${cbmc_bin}" "${flags[@]}" "${root}/verify/cbmc/matrix_index.c" \
  | tee /tmp/cbmc-matrix-index.log
grep -q "VERIFICATION SUCCESSFUL" /tmp/cbmc-matrix-index.log

echo "== CBMC: negative control (must fail) =="
set +e
"${cbmc_bin}" "${flags[@]}" "${root}/verify/cbmc/negative/off_by_one.c" \
  >/tmp/cbmc-negative-control.log 2>&1
status=$?
set -e

if [ "${status}" -eq 0 ]; then
  echo "::error::negative control passed unexpectedly; the CBMC gate is not working"
  exit 1
fi
if ! grep -q "VERIFICATION FAILED" /tmp/cbmc-negative-control.log; then
  cat /tmp/cbmc-negative-control.log
  echo "::error::negative control failed without a CBMC counterexample"
  exit 1
fi
echo "negative control reported VERIFICATION FAILED as expected"
