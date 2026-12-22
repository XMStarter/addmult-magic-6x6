import struct
f=open('hard.sample','rb')
g=open('selection','wb')
n=0
while x:=f.read(16):
 s,p,k=struct.unpack('=iQi',x)
 data=f.read(12*k)
 if k>=1220 and n<12:
  n+=1
  g.write(x+data)
