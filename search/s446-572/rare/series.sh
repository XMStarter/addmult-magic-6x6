#!/bin/sh
set -eu
lo="$1"; hi="$2"; step="${3:-1}"
k="$lo"
while [ "$k" -le "$hi" ];do
 if [ ! -e "log$k" ] || ! grep -q "^S=$k " "log$k";then
  ./wide "$k" "$k" 240 0 >"sol$k" 2>"log$k"
  if [ -s "sol$k" ];then cat "sol$k";exit 0;fi
 fi
 k=$((k+step))
done
