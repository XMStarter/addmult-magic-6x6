from pathlib import Path
s=Path("../e22/three/chart.cpp").read_text()
s=s.replace('N=9,ALL=(1<<9)','N=11,ALL=(1<<N)').replace('[9]','[N]').replace('[10]','[N+1]').replace('[512]','[1<<N]').replace('i<512','i<(1<<N)').replace('<9;','<N;').replace('==8)','==N-1)').replace('rank==9)','rank==N)').replace('1000000007','2147483647').replace('ab1234567','0123456789A').replace('s!="-"','s!="_"').replace('if(g)cout','if((z+1)%1000==0)cerr<<"n="<<z+1<<" cpu="<<clock()*1e-6<<endl;\n   if(g)cout')
Path('chart.cpp').write_text(s)
