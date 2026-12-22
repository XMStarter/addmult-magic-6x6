#!/bin/bash
# Hybrid full-sum check and measurement (22.12.2026): wide (v9 + hybrid) with gsum (v9 + stream input) on one machine.
cd /w
echo "=== START $(date -u +%FT%TZ)"
nvidia-smi --query-gpu=name,driver_version,memory.total --format=csv,noheader
grep -m1 'model name' /proc/cpuinfo; N=$(nproc); echo "nproc=$N"; free -g | sed -n 2p
(while true; do echo "MEM $(date -u +%T) $(free -m | awk 'NR==2{print $3}')"; sleep 5; done) > mem.log &
nvcc -O3 -std=c++17 -arch=native -o g10 gsum.cu 2>&1 | grep -i 'error' & P1=$!
(cd cpu && NTHR=8 bash build.sh > build.log 2>&1; echo "PGO build rc=$?"; tail -n 1 after) & P2=$!
wait $P1 $P2; cp cpu/wide wide; ls -la g10 wide
key(){ grep '^PAIR S=' $1 | sed -E 's/.*S=([0-9]+) P=([0-9]+) lines=([0-9]+).* calls=([0-9]+) pairs.* nodes=([0-9]+) leaves=([0-9]+).*/\1 \2 \3 \4 \5/'; }
for t in 611 696 800; do ./g10 t$t.txt 240 2> c.$t.err >/dev/null
  if diff -q <(key c.$t.err) tests_new/e$t.txt >/dev/null; then echo "CHECK g10 S=$t OK"; else echo "CHECK g10 S=$t FAIL"; fi; done
cut(){ grep "^$1" | sed -E 's/ nodes=[0-9]+ pairs=[0-9]+ branch=[0-9]+//; s/ cpu=.*//'; }
# sample 1/128 of S=700: hybrid with the GPU must give the same goals, tuples, hit, groups14, max, calls, leaves as the CPU
NTHR=$N NPROC=$N ./wide --training 700 240 0 > c700.sol 2> c700.log; echo "cpu700 rc=$?"
NTHR=$N NPROC=$((N-1)) GPU=./g10 GPULOG=g700.err ./wide --training 700 240 0 > h700.sol 2> h700.log; echo "hyb700 rc=$?"
grep HYBRID h700.log
if [ "$(cut TRAINING < c700.log)" = "$(cut TRAINING < h700.log)" ] && [ -n "$(cut TRAINING < c700.log)" ]; then echo "CHECK hybrid700 OK $(cut TRAINING < h700.log)"; else echo "CHECK hybrid700 FAIL"; cut TRAINING < c700.log; cut TRAINING < h700.log; fi
# full sum 800: hybrid, then CPU only
for mode in hyb cpu; do
  t0=$(date +%s)
  if [ $mode = hyb ]; then NTHR=$N NPROC=$((N-1)) GPU=./g10 GPULOG=g800.err ./wide 800 800 240 0 > $mode.sol800 2> $mode.log800; rc=$?
  else NTHR=$N NPROC=$N ./wide 800 800 240 0 > $mode.sol800 2> $mode.log800; rc=$?; fi
  echo "FULL800 $mode rc=$rc wall=$(( $(date +%s)-t0 )) sol=$(wc -c < $mode.sol800)"
  grep -E 'Setup|filter|enumeration|HYBRID|^S=' $mode.log800
  echo "MEMPEAK $(awk '{print $3}' mem.log | sort -n | tail -n 1) MB"
done
if [ "$(cut S= < hyb.log800)" = "$(cut S= < cpu.log800)" ] && [ -n "$(cut S= < cpu.log800)" ]; then echo "CHECK full800 hyb=cpu OK"; else echo "CHECK full800 FAIL"; fi
awk '/^PAIR S/{n++;for(i=1;i<=NF;i++){split($i,a,"=");if(a[1]=="host")h+=a[2];if(a[1]=="wait")w+=a[2];if(a[1]=="gpu")g+=a[2]}}END{print "GPU800 pairs",n,"host",h,"wait",w,"gpu",g}' g800.err
echo "=== END $(date -u +%FT%TZ)"
sleep infinity
