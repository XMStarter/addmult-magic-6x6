#define main legacy_main
#include "fast.cpp"
#undef main
int orig[N][R];
int idx(int a,int b){int u=max(a,b),v=min(a,b);return u*(u+1)/2+v;}
bool section(int i,int j,Vec &v){
   memcpy(A,orig,sizeof A);
   for(int t=0;t<D;t++){
      int f=idx(i,t),g=idx(j,t);
      for(int k=0;k<R;k++)A[g][k]+=orig[f][k];
   }
   for(int k=0;k<R;k++){
      A[idx(i,j)][k]+=orig[idx(i,i)][k];
      A[idx(j,j)][k]+=orig[idx(i,i)][k];
   }
   if(!cert(v)&&!solve(v))return false;
   int t=0;
   for(int a=0;a<D;a++)for(int b=0;b<=a;b++,t++){
      if(a==i||b==i)continue;
      __int128 z=0;for(int k=0;k<R;k++)z+=(__int128)A[t][k]*v[k];
      if(z>0)return true;
   }
   for(;t<K;t++){
      __int128 z=0;for(int k=0;k<R;k++)z+=(__int128)A[t][k]*v[k];
      if(z>0)return true;
   }
   return false;
}
void dump(Vec &v){
    Z x[14]{};
    for(int i=0;i<12;i++)x[seq[i]]=v[i],x[0]-=v[i];
    cout<<"[["<<x[0];for(int i=1;i<14;i++)cout<<","<<x[i];
    for(int i=12;i<used;i++)cout<<","<<v[i];
    cout<<"]]";
}
int main(int argc,char**argv){
   vector<Grid> G;int k,i;
   ifstream grids("input"),proof("fastproof");
   while(grids>>k){
      assert(k==D);Grid g;
      for(auto&v:g.cell){string s;assert(grids>>s);if(s!="_")for(char t:s)v.push_back(t=='A'?10:t-'0');}
      G.push_back(g);
   }
   int n=0,ok=0,nul=0;
   Vec prev[D][D]{};
   while(cin>>i>>k){
      string entry;assert(proof>>entry);
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      n++;
      if(argc>1&&n<atoi(argv[1]))continue;
      if(argc>2&&n>atoi(argv[2]))break;
      if(entry!="null")continue;
      nul++;
      build(G.at(i-1),rank);memcpy(orig,A,sizeof A);
      bool done=false;
      for(int a=0;a<D&&!done;a++)for(int b=D-1;b>a;b--){
          if(!section(a,b,prev[a][b])||!section(b,a,prev[b][a]))continue;
          cout<<n<<" ["<<a<<","<<b<<",";
          dump(prev[a][b]);cout<<",";dump(prev[b][a]);cout<<"]\n";
          ok++;done=true;break;
      }
   }
   cerr<<n<<" checked "<<ok<<" solved "<<nul<<" null CPU "<<clock()*1e-6<<endl;
}
