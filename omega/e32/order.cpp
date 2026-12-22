#include <bits/stdc++.h>
using namespace std;
string alphabet="pqabcdef",cell[16][36];
vector<long long> M[16];
int main(){
 ifstream f("lines.dat"),g("all.out");
 for(int n=0;n<16;n++){
  int N;f>>N;M[n].resize(N);for(auto&c:cell[n])f>>c;cell[n][0]="";
  for(auto&w:M[n])f>>w;
 }
 int id,no=0;
 while(g>>id){
 int lines[14];for(int&r:lines)g>>r;
 vector<array<int,3>> q[14];
 for(int i=0;i<14;i++)for(int j=0;j<36;j++)if(M[id][lines[i]]>>j&1){
  string C=cell[id][j];
  assert(C.size()<=3);
  int K[3];for(int z=0;z<C.size();z++)K[z]=alphabet.find(C[z]);
  for(int z=0;z<C.size();z++)for(int w=0;w<z;w++){
   q[i].push_back({K[z],K[w],8});q[i].push_back({K[w],K[z],8});
  }
  if(C.size()==3){
   int p[3]={0,1,2};
   do{q[i].push_back({K[p[0]],K[p[1]],K[p[2]]});}while(next_permutation(p,p+3));
  }
 }
 int cnt=0,ord[8];iota(ord,ord+8,0);
 do{
  bool excluded=false;
  for(int i=0;i<14&&!excluded;i++)for(int j=i+1;j<14&&!excluded;j++){
   int sc=0;
   for(int a=0;a<8&&sc!=3;a++)for(int b=a;b<8&&sc!=3;b++){
      for(int c=0;c<=8&&sc!=3;c++){
       if(c==1)c=b+1;
       int t[2]{};
       for(int l=0;l<2;l++)for(auto [u,v,w]:q[l?i:j]){
        if(ord[u]>=a&&ord[v]>=b&&(w==8?c==0:c&&ord[w]+1>=c))t[l]++;
       }
       if(t[0]!=t[1])sc|=1<<(t[1]<t[0]);
      }
   }
   if(sc!=3&&sc)excluded=true;
  }
  if(!excluded){cnt++;cout<<no;for(auto u:ord)cout<<" "<<u;cout<<"\n";}
 }while(next_permutation(ord,ord+8));
 assert(cnt==0);cerr<<no++<<" rem "<<cnt<<" CPU "<<clock()*1e-6<<endl;
 }
 assert(no==10);
}
