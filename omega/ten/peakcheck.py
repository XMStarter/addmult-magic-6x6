"""Independent check of the local structure of rows with a cell of degree five."""
from verify import parse
from collections import Counter
kinds=Counter()
for record in open('peak'):
    grid=parse(record)
    P=[i for i,c in enumerate(grid) if len(c)==5]
    assert len(P)==1
    i=P[0]
    assert i%6!=i//6 and i%6+i//6!=5
    k=i//6
    row=grid[6*k:6*k+6];col=grid[i%6::6]
    for line in row,col:line.remove(grid[i])
    if '' in col:row,col=col,row
    assert sorted(map(len,row))==[0,1,1,2,2]
    assert sorted(map(len,col))==[1,1,1,1,2]
    assert len(set(''.join(col)))==6
    assert sorted(''.join(w for w in row if len(w)==2))==sorted(w for w in col if len(w)==1)
    assert sorted(''.join(w for w in col if len(w)==2))==sorted(w for w in row if len(w)==1)
    h=sum(max(0,len(c)-2)for c in grid)
    kinds[h,grid[i].count('9')]+=1
print(sorted(kinds.items()))
