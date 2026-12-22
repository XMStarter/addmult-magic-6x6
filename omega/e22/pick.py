import sys
valid=set(map(int,open('left2')))&set(map(int,open(sys.argv[1])))
for i,s in enumerate(open('grids'),1):
    if i in valid:print(i,s.strip())
