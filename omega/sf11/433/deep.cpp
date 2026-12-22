#define main legacy_main
#include "fast.cpp"
#undef main
#include <sstream>
int idx(int a,int b){int u=max(a,b),v=min(a,b);return u*(u+1)/2+v;}
using Mat=int[N][R];
void move_form(const Mat &src,int i,int j){
   memcpy(A,src,sizeof A);
   for(int t=0;t<D;t++){
      int f=idx(i,t),g=idx(j,t);
      for(int k=0;k<R;k++)A[g][k]+=src[f][k];
   }
   for(int k=0;k<R;k++){
      A[idx(i,j)][k]+=src[idx(i,i)][k];
      A[idx(j,j)][k]+=src[idx(i,i)][k];
   }
}
bool positive(const Vec &v,int weak){
   int t=0;
   for(int a=0;a<D;a++)for(int b=0;b<=a;b++,t++){
      if(((weak>>a)|(weak>>b))&1)continue;
      __int128 z=0;for(int k=0;k<R;k++)z+=(__int128)A[t][k]*v[k];
      if(z>0)return true;
   }
   for(;t<K;t++){
      __int128 z=0;for(int k=0;k<R;k++)z+=(__int128)A[t][k]*v[k];
      if(z>0)return true;
   }
   return false;
}
string dump(const Vec &v){
    Z x[14]{};
    for(int i=0;i<12;i++)x[seq[i]]=v[i],x[0]-=v[i];
    ostringstream s;
    s<<"[["<<x[0];for(int i=1;i<14;i++)s<<","<<x[i];
    for(int i=12;i<used;i++)s<<","<<v[i];
    s<<"]]";
    return s.str();
}
Vec prevx[D][D];
string search(int dep,int weak,int &budget){
  Mat src;memcpy(src,A,sizeof src);
  for(int i=0;i<D;i++)for(int j=D-1;j>i;j--){
      if(--budget<0)return {};
      string z[2];int ind[2]={i,j};int done=0;
      for(int k=0;k<2;k++){
          int a=ind[k],b=ind[1-k];
          move_form(src,a,b);
          auto &v=prevx[a][b];
          const int nw=weak|(1<<a);
          if((cert(v)&&positive(v,nw))||(solve(v)&&positive(v,nw))){
             z[k]=dump(v);done++;
          }else if(dep==1)break;
      }
      if(done==1&&dep>1){
          int k=z[0].empty()?0:1;
          int a=ind[k],b=ind[1-k];
          move_form(src,a,b);
          z[k]=search(dep-1,weak|(1<<a),budget);
          done+=!z[k].empty();
      }
      if(done==2)return "["+to_string(i)+","+to_string(j)+","+z[0]+","+z[1]+"]";
  }
  return {};
}
int main(int argc,char**argv){
   vector<Grid> G;int k,i;
   ifstream grids("input");
   while(grids>>k){
      assert(k==D);Grid g;
      for(auto&v:g.cell){string s;assert(grids>>s);if(s!="_")for(char t:s)v.push_back(t=='A'?10:t-'0');}
      G.push_back(g);
   }
   int n=0,ok=0,p;
   while(cin>>p>>i>>k){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      n++;
      build(G.at(i-1),rank);
      int budget=argc>2?atoi(argv[2]):250;
      string z=search(argc>1?atoi(argv[1]):2,0,budget);
      if(!z.empty()){cout<<p<<" "<<z<<"\n";ok++;}
   }
   cerr<<n<<" checked "<<ok<<" solved CPU "<<clock()*1e-6<<endl;
}
