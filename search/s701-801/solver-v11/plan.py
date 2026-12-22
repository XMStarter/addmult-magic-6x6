#!/usr/bin/env python3
# Split sums between machines by speed (22.12.2026).
# usage: plan.py FROM TO NAME:SPEED [NAME:SPEED ...]
# SPEED: S=800-equivalent sums per hour (from a measured run: 3600*sum(w(S))/wall, w(S)=(S/800)^7.8).
import sys
a,b=int(sys.argv[1]),int(sys.argv[2])
sp={x.split(':')[0]:float(x.split(':')[1]) for x in sys.argv[3:]}
w={s:(s/800)**7.8 for s in range(a,b+1)}
load={k:0.0 for k in sp};asg={k:[] for k in sp}
for s in sorted(w,key=lambda s:-w[s]):
    k=min(sp,key=lambda k:(load[k]+w[s])/sp[k]);load[k]+=w[s];asg[k].append(s)
for k in sp:print(k,'%.1fh'%(load[k]/sp[k]),' '.join(map(str,sorted(asg[k]))))
