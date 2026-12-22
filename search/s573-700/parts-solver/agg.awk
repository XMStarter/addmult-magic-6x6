# Sum the logs of all parts of one sum into the log format of a whole run.
# Usage: awk -v S=610 -v K=16 -f agg.awk log0 log1 ... ; exit 0 only if all checks pass.
function die(m){print "ERROR " m > "/dev/stderr"; bad=1}
FNR==1{nf++}
/^filter raw=/{split($2,a,"=");split($3,b,"="); if(raw=="")raw=a[2]; else if(raw!=a[2])die("raw differs in " FILENAME); kf=b[2]}
/^part /{split($2,pk,"/"); split($3,a,"=");split($4,b,"=");
  if(pk[2]!=K)die("K mismatch in " FILENAME); if(seen[pk[1]]++)die("part " pk[1] " twice");
  if(kall=="")kall=a[2]; else if(kall!=a[2])die("kept_all differs in " FILENAME);
  ksum+=b[2]; np++}
/^windows=/{nw++; for(i=1;i<=NF;i++){ if($i=="depth"){for(j=i+1;j<=NF;j++)dep[j-i]+=$j; nd=NF-i; break}
  split($i,a,"="); if(!(a[1] in wv))wo[++nwo]=a[1]; wv[a[1]]+=a[2]}}
$1=="S="S || $1 ~ /^(S|TRAINING)=/{
  ns++; tag=$1
  for(i=2;i<=NF;i++){split($i,a,"=");k=a[1];v=a[2]; if(!(k in sv))so[++nso]=k
    if(k=="goals"){ if(k in sv && sv[k]!=v)die("goals differ in " FILENAME); sv[k]=v }
    else if(k=="tuples"||k=="max"){ if(!(k in sv)||v+0>sv[k]+0)sv[k]=v }
    else sv[k]+=v }}
END{
  if(ns!=nf||nw!=nf)die("each log needs one windows line and one S= line: logs=" nf " S=" ns " windows=" nw)
  if(K!=""&&nf!=K)die("expected " K " logs, got " nf)
  if(np>0){ if(np!=nf)die("part line missing"); if(ksum!=kall)die("kept sum " ksum " != kept_all " kall)
    if(raw!="")print "filter raw=" raw " kept=" kall }
  l="windows=" wv["windows"]; for(i=2;i<=nwo;i++)l=l " " wo[i] "=" wv[wo[i]]; l=l " depth"; for(j=1;j<=nd;j++)l=l " " dep[j]; print l
  l=tag; for(i=1;i<=nso;i++)l=l " " so[i] "=" sv[so[i]]; print l
  exit bad}
