import sys
tag=sys.argv[1]
a=open(tag+'.shift');b=open(tag+'.lift');c=open(tag+'.aff')
with open(tag+'.second','w')as f:
    for s in a:
        if s.startswith('null'):s=next(b)
        if s.startswith('null'):s=next(c)
        f.write(s)
assert not b.readline() and not c.readline()
