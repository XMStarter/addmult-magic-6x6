set -u
s=$1; cd "$(dirname "$0")"
[ -e STOP ] && exit 0
if [ -e log$s ] || [ -e sol$s ]; then echo "$s SKIP exists" >>queue.log; exit 0; fi
echo "$s start $(date '+%F %T')" >>queue.log
/usr/bin/time -v -o time$s ./wide $s $s 240 0 >sol$s 2>log$s; rc=$?
if [ -s sol$s ]; then echo "$s CANDIDATE rc=$rc" >>queue.log; touch STOP; exit 0; fi
g=$(grep "^S=$s " log$s | sed 's/.* goals=\([0-9]*\) .*/\1/')
a=$(grep -h "^S=$s goals=" ../audit/log5* | sort -u | sed 's/.*goals=\([0-9]*\) .*/\1/')
v=FAIL; [ $rc = 0 ] && [ -n "$g" ] && { [ -z "$a" ] && v="OK no-audit" || { [ "$g" = "$a" ] && v="OK audit"; }; }
echo "$s $v rc=$rc goals=$g $(grep '^filter' log$s) $(grep -o 'cpu=.*' log$s) $(date '+%F %T')" >>queue.log
case "$v" in FAIL) touch STOP;; esac
