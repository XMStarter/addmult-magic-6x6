#!/bin/bash
# Full sums on one machine with one or more GPUs (vast.ai), hybrid v11 (22.12.2026): one feeder per GPU.
# Payload as in run.sh; on the machine: bash /w/run_range.sh S1 S2 ... (the sums, in this order)
# Verdict per sum as in s573-700/solver/one.sh: OK when rc=0, S= line with goals present and empty sol;
# CANDIDATE (non-empty sol) or FAIL stop the run. One RESULT line per sum goes to the console (vast logs).
cd /w; SUMS="$*"; N=$(nproc)
# containers may see all host threads but have a CPU quota: use the quota
if [ -r /sys/fs/cgroup/cpu.max ]; then read q p < /sys/fs/cgroup/cpu.max; [ "$q" != max ] && N=$(( (q+p-1)/p )); fi
[ $N -gt $(nproc) ] && N=$(nproc)
[ $N -gt 1000 ] && N=1000   # wide allows at most 1024 workers
G=$(nvidia-smi -L | grep -c '^GPU'); [ $G -ge 1 ] || { echo "NO GPU"; sleep infinity; }
W=$((N-G)); [ $W -ge 1 ] || W=1   # one thread per GPU feeder, the rest are CPU workers
# memory: limit of the container (cgroup) or the machine; setup threads hold up to ~2.5 GB each at S~900, the groups ~30 GB
MEMG=$(( $(awk '/MemTotal/{print $2}' /proc/meminfo)/1048576 ))
if [ -r /sys/fs/cgroup/memory.max ] && [ "$(cat /sys/fs/cgroup/memory.max)" != max ]; then MEMG=$(( $(cat /sys/fs/cgroup/memory.max)/1073741824 )); fi
ST=$(( (MEMG-35)*2/5 )); [ $ST -lt 4 ] && ST=4; [ $ST -gt $N ] && ST=$N
export SETUPTHR=$ST
echo "=== RANGE $SUMS START $(date -u +%FT%TZ)"
nvidia-smi --query-gpu=name,memory.total --format=csv,noheader; grep -m1 'model name' /proc/cpuinfo; echo "nproc=$(nproc) used=$N gpus=$G workers=$W mem=${MEMG}G setupthr=$ST"; free -g | sed -n 2p
nvcc -O3 -std=c++17 -arch=native -o g10 gsum.cu 2>&1 | grep -i 'error' & P1=$!
(cd cpu && NTHR=8 bash build.sh > build.log 2>&1; echo "PGO build rc=$?") & P2=$!
wait $P1 $P2; cp cpu/wide wide
[ -x g10 ] && [ -x wide ] || { echo "BUILD FAIL"; sleep infinity; }
key(){ grep '^PAIR S=' $1 | sed -E 's/.*S=([0-9]+) P=([0-9]+) lines=([0-9]+).* calls=([0-9]+) pairs.* nodes=([0-9]+) leaves=([0-9]+).*/\1 \2 \3 \4 \5/'; }
for t in 611 696 800; do ./g10 t$t.txt 240 2> c.$t.err >/dev/null
  diff -q <(key c.$t.err) tests_new/e$t.txt >/dev/null || { echo "CHECK g10 S=$t FAIL"; sleep infinity; }; done
cut(){ grep "^$1" | sed -E 's/ nodes=[0-9]+ pairs=[0-9]+ branch=[0-9]+//; s/ cpu=.*//'; }
NTHR=$N NPROC=$N ./wide --training 700 240 0 > c700.sol 2> c700.log
NTHR=$N NPROC=$W GPU=./g10 GPUN=$G GPULOG=g700.err ./wide --training 700 240 0 > h700.sol 2> h700.log
[ "$(cut TRAINING < c700.log)" = "$(cut TRAINING < h700.log)" ] && [ -n "$(cut TRAINING < c700.log)" ] || { echo "CHECK hybrid700 FAIL"; sleep infinity; }
echo "CHECKS OK $(date -u +%T)"
(while true; do free -m | awk 'NR==2{print $3}' > mem.now; sleep 5; done) &
for s in $SUMS; do
  echo 0 > mem.peak; (while true; do m=$(cat mem.now 2>/dev/null); m=${m:-0}; [ "$m" -gt "$(cat mem.peak)" ] && echo $m > mem.peak; sleep 5; done) & MP=$!
  t0=$(date +%s)
  timeout ${SUMTIMEOUT:-14400} env NTHR=$N NPROC=$W GPU=./g10 GPUN=$G GPULOG=g$s.err ./wide $s $s 240 0 > sol$s 2> log$s; rc=$?
  kill $MP
  g=$(grep "^S=$s " log$s | sed 's/.* goals=\([0-9]*\) .*/\1/')
  v=FAIL; [ -s sol$s ] && v=CANDIDATE; [ $v = FAIL ] && [ $rc = 0 ] && [ -n "$g" ] && v="OK no-audit"
  echo "RESULT $s $v rc=$rc wall=$(( $(date +%s)-t0 )) mem=$(cat mem.peak)MB $(grep '^filter' log$s) $(grep '^HYBRID' log$s | sed 's/HYBRID //') $(grep "^S=$s " log$s)"
  [ "$v" = "OK no-audit" ] || { echo "STOP at $s: $v"; cat sol$s; tail -n 5 log$s; break; }
done
echo "=== RANGE END $(date -u +%FT%TZ)"
sleep infinity
