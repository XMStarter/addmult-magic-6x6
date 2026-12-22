from sets import *
count=0
for S in sets():
 assert len(set(S))==36 and len({pack([s]) for s in S})==36
 L=list(lines(S))
 assert all(Counter(''.join(S[i] for i in row))==Counter('pppqqabcdef') for row in L)
 print(len(L),*['1' if not x else x for x in S])
 print(*[sum(1<<j for j in f) for f in L])
 count+=1
assert count==16
