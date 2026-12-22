from pathlib import Path
src=Path('../pivot2/sum.cpp').read_text()
src=src.replace('vector<vector<Line>> groups;','''vector<vector<U>> groups;
inline U encode(int a,int b,int c,int d,int e,int f){
 return U(a)|(U(b)<<10)|(U(c)<<20)|(U(d)<<30)|(U(e)<<40)|(U(f)<<50);
}
inline Line unpack(U w){
 Line q;
 for(int k=0;k<6;k++){q.a[k]=w&1023;w>>=10;}
 return q;
}''').replace('push_back({a,b,c,d,e,f})','push_back(encode(a,b,c,d,e,f))').replace('solve(gs[i],groups[i]);','''static vector<Line> a;
    a.resize(groups[i].size());
    transform(groups[i].begin(),groups[i].end(),a.begin(),unpack);
    solve(gs[i],a);''')
Path('sum.cpp').write_text(src)
