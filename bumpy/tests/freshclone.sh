#!/bin/sh
# `make check` from a fresh clone of the committed tree (HEAD; what is not committed is not
# tested), with no build/: what someone who clones the tree sees. A gate step
# once needed build/libs (SDL3); a dependency on build/ shows here. Then the plant: the clone's port
# step without --check must fail, because nothing built SDL3 there.
set -u
T=build/controls/freshclone; rm -rf $T && mkdir -p $T
E=$(cd "${EXHUME:-../exhume}" && pwd); export EXHUME=$E      # the clone's own submodule is empty
git clone -q "$(git rev-parse --show-toplevel)" $T/repo && mv $T/repo/bumpy $T/tree || { echo "FAIL  freshclone: git clone"; exit 1; }
[ ! -e $T/tree/build ] || { echo "FAIL  freshclone: the clone has a build/"; exit 1; }
( cd $T/tree && make check ) > $T/check.log 2>&1 || { grep '^FAIL\|^fail' $T/check.log | head -3; echo "FAIL  freshclone: make check fails in a fresh clone of $(git rev-parse --short HEAD)"; exit 1; }
grep -q 'CHECK PASSED' $T/check.log || { echo "FAIL  freshclone: no 'CHECK PASSED' in the clone's make check"; exit 1; }
n=$(grep -c '^pass ' $T/check.log)
sed -i 's|/tools/portbuild.py --config {config} --check"|/tools/portbuild.py --config {config}"|' $T/tree/exhume.toml
grep -q 'portbuild.py --config {config} --check' $T/tree/exhume.toml && { echo "FAIL  freshclone: the plant was not made"; exit 1; }
( cd $T/tree && make check ) > $T/plant.log 2>&1 && { echo "FAIL  freshclone: the plant (the port step needing SDL3) passed"; exit 1; }
echo "ok    freshclone: make check passes in a fresh clone of $(git rev-parse --short HEAD) ($n steps); the port step needing SDL3 there fails"
