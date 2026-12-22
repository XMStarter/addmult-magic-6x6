#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
struct Mask{
 U a[20]{};
 void set(int j){a[j>>6]|=1ull<<(j&63);}
 Mask operator&(const Mask&r)const{Mask z;for(int i=0;i<20;i++)z.a[i]=a[i]&r.a[i];return z;}
 int count()const{int n=0;for(U u:a)n+=popcount(u);return n;}
};
#define EACH(j,M) for(int off=0,j=0;off<20;off++)for(U bits=(M).a[off];bits&&(j=(off<<6)+countr_zero(bits),true);bits&=bits-1)
constexpr U all=(1ULL<<36)-1;
U line[1300];Mask disj[1300],crossm[1300],cell[36],base;
int n,which,rows[6],cols[6];
long long nr,nc,nd,ok;
string S[36];
void col(int d,U left,Mask x,Mask y){
 if(d==6){
   nc++;
   if(cols[0]<rows[0])return;
   EACH(j,y){
     auto z=y&disj[j];EACH(k,z)if(k>j){
       nd++;bool fine=true;
       for(int a=0;a<6&&fine;a++){
          int b=0;while(!(rows[a]>=0 && (line[rows[a]]&line[cols[b]]&line[j])))b++;
          int c=0;while(!(line[cols[b]]&line[rows[c]]&line[k]))c++;
          int e=0;while(!(line[cols[e]]&line[rows[c]]&line[j]))e++;
          fine=bool(line[rows[a]]&line[cols[e]]&line[k]);
       }
       if(fine){
        ok++;
        {
         cout<<which;for(auto u:rows)cout<<" "<<u;for(auto u:cols)cout<<" "<<u;
         cout<<" "<<j<<" "<<k<<"\n";
        }
       }
     }
   }
   return;
 }
 int i=countr_zero(left);
 Mask f=x&cell[i];
 EACH(j,f){
   if(!d&&j<rows[0])continue;
   Mask u=y&crossm[j];
   if(u.count()<2)continue;
   cols[d]=j;col(d+1,left^line[j],x&disj[j],u);
 }
}
void row(int d,U left,Mask x,Mask y){
 if(d==6){
   nr++;
   col(0,all,y,y);
   return;
 }
 int i=countr_zero(left);
 Mask f=x&cell[i];
 EACH(j,f){
   Mask u=y&crossm[j];
   if(u.count()<8)continue;
   rows[d]=j;row(d+1,left^line[j],x&disj[j],u);
 }
}
int main(){
 for(which=0;which<16;which++){
 cin>>n;assert(cin&&n>0&&n<=1280);for(auto&s:S)cin>>s;
 for(int i=0;i<n;i++)cin>>line[i];
 assert(cin);
 nr=nc=nd=ok=0;
 memset(disj,0,sizeof disj);memset(crossm,0,sizeof crossm);memset(cell,0,sizeof cell);base={};
 for(int i=0;i<n;i++){
   base.set(i);
   for(U q=line[i];q;q&=q-1)cell[countr_zero(q)].set(i);
   for(int j=0;j<n;j++){
     int r=popcount(line[i]&line[j]);if(!r)disj[i].set(j);if(r==1)crossm[i].set(j);
   }
 }
 row(0,all,base,base);
 cerr<<which<<" rows="<<nr<<" grids="<<nc<<" diagonals="<<nd<<" valid="<<ok<<" cpu="<<clock()*1e-6<<endl;
 }
}
