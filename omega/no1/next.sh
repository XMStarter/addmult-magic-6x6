set -eu
test "$(wc -l <orders)" = 184174
test "$(wc -l <fastproof)" = 184174
test -s split.log
awk 'FILENAME=="sproof"{done[$1]=1;next}FILENAME=="fastproof"{if($0=="null")need[FNR]=1;next}(FNR in need)&&!(FNR in done){print FNR,$0}' sproof fastproof orders >nosplit
cut -d' ' -f2- nosplit | ./liftfast >liftproof 2>lift.log
paste nosplit liftproof | awk '$NF=="null"{NF--;print}' >nolift
wc -l nosplit nolift
./deep 2 300 <nolift >deep.out 2>deep.log
cat deep.log
