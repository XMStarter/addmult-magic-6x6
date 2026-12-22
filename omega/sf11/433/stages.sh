#!/bin/sh
set -eu
./order <input >orders 2>order.log
./fast <orders >fastproof 2>fast.log
./split <orders >sproof 2>split.log
awk 'NR==FNR{x[$1]=1;next}FNR in x {next}{print FNR,$0}' sproof orders >nosplit
awk '$1=="null"{print NR}' fastproof >null
awk 'NR==FNR{x[$1]=1;next}$1 in x' null nosplit >nolow
cut -d' ' -f2- nolow |./liftfast >liftproof 2>lift.log
paste nolow liftproof |awk '$NF=="null"{$NF="";print}' >nolift
./deep 2 300 <nolift >deep.out 2>deep.log
wc -l orders fastproof null sproof nolow liftproof nolift deep.out
