#include <iostream>
#include <cstdint>
#include <ctime>
#include <string>
#include <cstdlib>
using namespace std;
using U=uint64_t;
using I=unsigned;
constexpr int N=9,ALL=(1<<9)-1;
inline U neg(U x){return (x<<32)|(x>>32);}
inline I active(U x){return I(x|(x>>32));}
inline U add(U x,U y){
 U z=x|y,t=neg(z);
 return (z&~t)^((x&y)|neg(x&y));
}
inline U sgn(U x,int s){return s==1?x:neg(x);}
inline int coeff(U x,int i){return int(x>>i&1)-int(x>>(32+i)&1);}
#define FOR(i,m) for(I st##i=m,i;st##i && ((i=__builtin_ctz(st##i)),true);st##i&=st##i-1)
constexpr I rm=(1<<13)-1;
struct Basis{
 U b[13]={},deps[10]={};
 int d=0;
 U red(U x)const{
    I m;
    while((m=active(x)&rm)){
       int j=__builtin_ctz(m);
       if(!b[j])break;
       x=add(x,sgn(b[j],-coeff(x,j)));
    }
    return x;
 }
 bool put(U x){
    x=red(x);if(!(active(x)&rm)){if(x)deps[d++]=x;return false;}
    int j=__builtin_ctz(active(x));
    b[j]=sgn(x,coeff(x,j));return true;
 }
};
struct Cell{int len=0;int x[8];U v;};
Cell C[36];
int nc=0;
U V[36];
U adj[9];
long long counters[16],nu[12],branch[12];
struct Rank{
 static constexpr int P=1000000007;
 int a[13][13]={},r=0;
 void put(int*b){
    for(int i=0;i<13;i++)if(b[i]){
       if(a[i][i]){
          for(int j=i+1;j<13;j++)b[j]=(1ll*b[j]*a[i][i]-1ll*b[i]*a[i][j])%P;
       }else{
          for(int j=i;j<13;j++)a[i][j]=b[j];
          r++;return;
       }
    }
 }
};
struct H{
 U done=0;
 I pre[9]={},eq[9]={},lo=0,force=0;
 int code[9]={},sign[9]={};
 H(){for(int i=0;i<9;i++)eq[i]=1<<i;}
};
int at=0,branchdepth=0,why;
bool check(H old,int depth);
int allcells[36][9];
struct Chart{
 const Basis& b;
 int pivot;
 int signs;
 int budget=48;
 int mode;
 bool eval(int *a,int step){
   if(--budget<0)return true;
   int t[13]={};
   if(mode==0){
      int tau=a[pivot];
      for(int h=0;h<nc;h++){
         auto &c=C[h];int prev=0,v=0;
         for(int j=0;j<c.len;j++){
            int y=c.x[j]==pivot?1:a[c.x[j]];
            v=(v*(1+tau*y)+prev*y)%81;prev+=y;
         }
         FOR(i,active(c.v))t[i]+=v*coeff(c.v,i);
      }
   }else{
      for(int h=0;h<36;h++){
         int y=1;
         for(int i=0;i<9;i++)for(int j=0;j<allcells[h][i];j++)
             y=y*(i==pivot?3:((signs>>i&1)?-a[i]:a[i]))%81;
         FOR(i,active(V[h]))t[i]+=y*coeff(V[h],i);
      }
   }
   U v=0;
   for(int i=0;i<13;i++){
      if(t[i]%step)abort();
      int x=(t[i]/step%3+3)%3;
      if(x)v|=1ull<<(i+(x==2?32:0));
   }
   U sol=b.red(v);
   if(active(sol)&rm)return false;
   if(step==27)return true;
   return expand(a,step,sol,0);
 }
 bool expand(int*a,int step,U sol,int k){
   if(k<b.d)return expand(a,step,sol,k+1)||expand(a,step,add(sol,b.deps[k]),k+1)||expand(a,step,add(sol,neg(b.deps[k])),k+1);
   int f[9];for(int i=0;i<9;i++)f[i]=a[i]+step*coeff(sol,13+i);
   return eval(f,step*3);
 }
};
struct Cone{
 H old;int depth;
 U E[N][N]{};
 I neighbor[N]{};
 int low[N]{},q[N]{},sign[N]{};
 I L=0,M=0,rest=N;
 int r=0;
 Basis base,mat;
 bool lift(int*a,int *w,I mid,I act){
    U jac[9]={},gap[10]={},even=0,odd=0,c1=0,c2=0;
    int rows[13]={};
    for(int t=0;t<nc;t++){
       auto&c=C[t];U v=c.v;
       int z=0;
       for(int j=0;j<c.len;j++)for(int k=0;k<j;k++){
          int x=c.x[j],y=c.x[k];
          int e=(L>>x&1?-low[x]:q[x]),f=(L>>y&1?-low[y]:q[y]);
          if(!e&&!f){} // zero exponents denote possible middle
          if(e+f==0){
             if(a[y])jac[x]=add(jac[x],sgn(v,a[y]));
             if(a[x])jac[y]=add(jac[y],sgn(v,a[x]));
             z+=a[x]*a[y];
          }
          if(!a[x]||!a[y])continue;
          U h=sgn(v,a[x]*a[y]);
          if(e+f==1){
             if(e<0||f<0)gap[max(e,f)]=add(gap[max(e,f)],h);
             else even=add(even,h);
          }
          if(e==1&&f==1)odd=add(odd,h);
          for(int l=0;l<k;l++){
             int r=c.x[l];
             if(!a[r])continue;
             U d=sgn(h,a[r]);
             if(!e&&!f&&!w[r])c2=add(c2,d);
             if((e==1&&f==1&&w[r]==-1)||(e+f==0&&w[r]==1&&e!=0))c1=add(c1,d);
          }
       }
       if(z)FOR(h,active(v))rows[h]+=z*coeff(v,h);
    }
    if(!L){
       int z=__builtin_ctz(mid);
       Basis g;int rank=0;
       for(int i=0;i<N;i++)if(i!=z)rank+=g.put(jac[i]|(1ull<<(13+i)));
       int v[9];for(int i=0;i<9;i++)v[i]=i==z?0:a[i];
       if(rank==8){
          bool zero=true;
          for(int h=0;h<13;h++)if(rows[h])zero=false;
          bool full=g.put(c2|(1ull<<(13+z)));
          if(zero&&full)return false;
          if(zero&&!full&&__builtin_popcount(mid)>=2){
             int sums[8][13]={};
             for(int t=0;t<nc;t++){
                auto&c=C[t];int terms[8]={1};
                for(int j=0;j<c.len;j++)for(int l=j+1;l>0;l--)terms[l]+=a[c.x[j]]*terms[l-1];
                for(int d=2;d<=c.len;d++)FOR(h,active(c.v))sums[d][h]+=terms[d]*coeff(c.v,h);
             }
             for(auto&r:sums)for(int x:r)if(x)zero=false;
             if(zero)return false;
          }
       }else g.put(c2|(1ull<<(13+z)));
       Chart chart{g,z,0,48,0};
       return chart.eval(v,3);
    }
    Basis b;for(auto u:jac)b.put(u);
    U v=0;
    for(int i=0;i<13;i++){
       if(rows[i]%3)abort();
       int x=(rows[i]/3%3+3)%3;
       if(x)v|=1ull<<(i+(x==2?32:0));
    }
    U cases[512]={v};int n=1;
    for(auto g:gap)if(g){
        for(int e=0;e<n;e++)cases[e+n]=add(cases[e],g);
        n*=2;
    }
    for(int e=0;e<n;e++){
       U d=cases[e];
       if(!b.red(d)||!b.red(add(d,even)))return true;
       for(U y:{d,add(d,even)})if(!b.red(add(y,c2))||!b.red(add(y,neg(c2))))return true;
    }
    if(mid)return false;
    auto rec=[&](auto&&rec,I rem,U u,I used)->bool{
      for(int e=0;e<n;e++){
         U d=add(cases[e],u);
         if(!b.red(d)||!b.red(add(d,c1))||!b.red(add(d,neg(c1))))return true;
      }
      while(rem){
         int i=__builtin_ctz(rem);rem&=rem-1;
         U delta=0;
         FOR(j,used)delta=add(delta,sgn(E[i][j],a[j]));
         U d=add(u,E[i][i]);
         for(int s:{1,-1}){
             a[i]=s;
             if(rec(rec,rem,add(d,sgn(delta,s)),used|(1<<i)))return true;
         }
         a[i]=0;
      }
      return false;
    };
    I used=0;FOR(i,act)if(q[i]==1)used|=1<<i;
    if(rec(rec,M,0,0)||rec(rec,M,odd,used))return true;
    return false;
 }
 bool answer(U sol,I mid){
    I act=active(sol)>>13;
    if(!mid&&!act)return false;
    int a[N],w[N];
    for(int i=0;i<N;i++){
       a[i]=mid>>i&1?sign[i]:act>>i&1?coeff(sol,13+i):L>>i&1?sign[i]:0;
       w[i]=L>>i&1?-low[i]:act>>i&1?q[i]:0;
    }
    I selected=mid|act|L;
    if(depth){
      FOR(i,selected){
         if(old.sign[i]&&a[i]!=old.sign[i])return false;
         FOR(j,old.eq[i]&selected)if(w[j]!=w[i])return false;
         FOR(j,old.pre[i]&selected)if(w[j]>=w[i])return false;
         FOR(j,(old.eq[i]|old.pre[i])&~selected)if(q[j]>=w[i])return false;
      }
    }
    U taken=0;I relevant=0;bool live=false;
    for(int t=0;t<nc;t++)if(!(old.done>>t&1)){
       auto&c=C[t];int z=0;I mask=0;
       for(int j=0;j<c.len;j++)for(int k=0;k<j;k++){
         int x=c.x[j],y=c.x[k];
         if(a[x]&&a[y]&&w[x]+w[y]==0)mask|=(1<<x)|(1<<y),z+=a[x]*a[y];
       }
       if(z%3)live=true;
       if(mask)taken|=1ull<<t,relevant|=mask;
    }
    if(!taken)return false;
    if(live&&!depth&&!lift(a,w,mid,act))return false;
    if(depth>=4){why=depth;return true;}
    H next=old;
    next.done|=taken;next.lo=L;next.force=mid;
    I known=L|mid|act;
    FOR(i,known){
       next.sign[i]=a[i];if(L>>i&1)next.code[i]=low[i];
       FOR(j,known)if(w[j]<w[i])next.pre[i]|=1<<j;else if(w[j]==w[i])next.eq[i]|=1<<j;
       FOR(j,ALL&~known)if(q[j]>=w[i])next.pre[j]|=1<<i;
    }
    return check(next,depth+1);
 }
 bool comb(U u,I mid,int i){
   if(i==mat.d)return answer(u,mid);
   return comb(u,mid,i+1)||comb(add(u,mat.deps[i]),mid,i+1)||comb(add(u,neg(mat.deps[i])),mid,i+1);
 }
 bool middle(I rem,I mid,U value){
    if(mid||mat.d){
       U sol=mat.red(value);
       if(!(active(sol)&rm)&&comb(sol,mid,0))return true;
    }
    while(rem){
       int i=__builtin_ctz(rem);rem&=rem-1;
       U z=0;FOR(j,mid&neighbor[i])z=add(z,sgn(E[i][j],sign[j]));
       U v=add(value,E[i][i]);
       sign[i]=1;if(middle(rem,mid|(1<<i),add(v,z)))return true;
       if(mid||L){sign[i]=-1;if(middle(rem,mid|(1<<i),add(v,neg(z))))return true;}
    }
    return false;
 }
 bool lowsigns(I rem){
    if(rem){
       int i=__builtin_ctz(rem);rem&=rem-1;
       sign[i]=1;if(old.sign[i]>=0&&lowsigns(rem))return true;
       sign[i]=-1;
       if((L!=(rem|(1u<<i))||depth)&&old.sign[i]<=0&&lowsigns(rem))return true;
       return false;
    }
    mat=base; M=0;
    FOR(i,ALL^L){
       int k=q[i]=0;U b=0;
       FOR(j,neighbor[i]&L){
          if(low[j]>k)b=0,k=low[j];
          if(low[j]==k)b=add(b,sgn(E[i][j],sign[j]));
       }
       if(k)q[i]=k,mat.put(add(b,1ull<<(13+i)));
       else M|=1<<i;
    }
    return middle(M,0,0);
 }
 bool lowsets(I can,int n){
   if((old.force&~L)==0&&lowsigns(L))return true;
   if(!can)return false;
   I poss=can;
   FOR(i,can)if((old.pre[i]&~L)||(neighbor[i]&(1<<i)))poss^=1u<<i;
   if(old.force&~L)poss&=old.force;
   for(I u=poss;u;u=(u-1)&poss){
      if((old.force&~L)&~u)continue;
      I omit=0,need=0;
      FOR(i,u){omit|=neighbor[i];need|=old.eq[i];}
      if((omit&u)||(need&~u))continue;
      FOR(i,L)low[i]++;
      FOR(i,u)low[i]=1;
      L|=u;
      if(lowsets(can&~(omit|u),n+1))return true;
      L^=u;
      FOR(i,L)low[i]--;
   }
   return false;
 }
 bool run(){
   int dep=0,rank=0;
   for(int t=0;t<nc;t++){
     auto &c=C[t];
     if(old.done>>t&1){if(!base.put(c.v))dep++;else rank++; continue;}
     for(int j=0;j<c.len;j++)for(int k=0;k<j;k++){
       int x=c.x[j],y=c.x[k];
       neighbor[x]|=1<<y;neighbor[y]|=1<<x;
       E[x][y]=add(E[x][y],c.v);E[y][x]=E[x][y];
     }
   }
   if(dep){
      Rank ref;
      for(int i=0;i<nc;i++)if(old.done>>i&1){
        int x[13];for(int j=0;j<13;j++)x[j]=coeff(C[i].v,j);ref.put(x);
      }
      if(ref.r!=rank||rank==12){why=10;return true;}
   }
   if(__builtin_popcountll(old.done)==nc){why=10;return true;}
   L=old.lo;I can=ALL^L;
   FOR(i,L){can&=~neighbor[i];low[i]=old.code[i];}
   return lowsets(can,0);
 }
};
bool check(H old,int depth){
 counters[depth]++;
 Cone c;c.depth=depth;c.old=old;
 return c.run();
}
void init(){
 for(int h=0;h<36;h++){
   int i=h/6,j=h%6;
   int t=(1<<i)|(1<<(6+j))|((i==j)<<12);
   V[h]=i+j==5?neg(rm^t):t;
 }
}

U masks[9],parity[9],vx[3][4096],negset[512];
void setup(){
 for(int k=0;k<3;k++)for(int i=1;i<4096;i++)
    vx[k][i]=add(vx[k][i&(i-1)],V[12*k+__builtin_ctz(i)]);
}
U eval(U x){
 return add(vx[0][x&4095],add(vx[1][x>>12&4095],vx[2][x>>24]));
}
bool exact3(int z,int signs,Basis&b){
 constexpr int lim=32,mod=531441;
 int y[9];for(int&i:y)i=1;
 for(int k=3;k<mod;k*=3){
   int r[13]={};
   for(int h=0;h<36;h++){
      int v=1;
      for(int i=0;i<9;i++)for(int j=0;j<allcells[h][i];j++)
         v=1ll*v*(i==z?3:(signs>>i&1)?-y[i]:y[i])%mod;
      FOR(i,active(V[h]))r[i]+=v*coeff(V[h],i);
   }
   U v=0;
   for(int i=0;i<13;i++){
      if(r[i]%k)abort();
      int x=(r[i]/k%3+3)%3;
      if(x)v|=1ull<<(i+(x==2?32:0));
   }
   U sol=b.red(v);
   if(active(sol)&rm)return false;
   for(int i=0;i<9;i++)y[i]+=k*coeff(sol,13+i);
 }
 int num[9],den[9];bool bad=false;
 for(int i=0;i<9;i++){
   int a=i==z?3:(signs>>i&1)?-y[i]:y[i];
   bool found=false;
   for(int d=1;d<=lim;d++)if(d%3){
      int t=(a*d%mod+mod+mod/2)%mod-mod/2;
      if(t>=-lim&&t<=lim){
         num[i]=t;den[i]=d;found=true;
         bad|=t<2*d||t%d;
         break;
      }
   }
   if(!found)return true;
 }
 if(!bad)return true;
 long long rows[13]={};
 for(int h=0;h<36;h++){
    long long prod=1;
    for(int i=0;i<9;i++)for(int k=0;k<1+(i<2);k++)prod*=k<allcells[h][i]?num[i]:den[i];
    FOR(i,active(V[h]))rows[i]+=prod*coeff(V[h],i);
 }
 for(auto x:rows)if(x)return true;
 return false;
}
bool familyQ(int J[9][13],int S[36]){
 Rank g;
 for(int i=0;i<13;i++){
   int a[13]={};for(int j=0;j<9;j++)a[j]=J[j][i];g.put(a);
 }
 int q[36][9];
 for(int h=0;h<36;h++){
    int*u=q[h];
    for(int i=0;i<9;i++)u[i]=allcells[h][i];
    for(int i=0;i<9;i++)if(g.a[i][i]){
       for(int j=0;j<9;j++)if(j!=i)u[j]=(1ll*u[j]*g.a[i][i]-1ll*u[i]*g.a[i][j])%Rank::P;
       u[i]=0;
    }
 }
 for(int h=0;h<36;h++){
   int r[13]={};
   for(int j=0;j<36;j++){
     bool ok=true;for(int i=0;i<9;i++)if((q[h][i]-q[j][i])%Rank::P)ok=false;
     if(ok)FOR(i,active(V[j]))r[i]+=S[j]*coeff(V[j],i);
   }
   for(int x:r)if(x)return false;
 }
 return true;
}
bool tangent(U set,Basis&b,int rank){
 if(rank==9)return false;
 if(!rank)return true;
 int L[9][13]={},S[36];
 for(int h=0;h<36;h++){
   S[h]=(negset[set]>>h&1)?-1:1;
   FOR(i,active(V[h]))for(int j=0;j<9;j++)L[j][i]+=S[h]*allcells[h][j]*coeff(V[h],i);
 }
 Rank ref;
 for(auto &l:L){int a[13];for(int i=0;i<13;i++)a[i]=l[i];ref.put(a);}
 if(ref.r!=rank)return true;
 U keys[36]={};
 for(int h=0;h<36;h++)for(int k=0;k<b.d;k++){
    int t=0;for(int j=0;j<9;j++)t+=coeff(b.deps[k],13+j)*allcells[h][j];
    keys[h]|=U(t+8)<<(4*k);
 }
 bool family=true;
 for(int h=0;h<36&&family;h++){
    int R[13]={};
    for(int j=0;j<36;j++)if(keys[h]==keys[j])FOR(i,active(V[j]))R[i]+=S[j]*coeff(V[j],i);
    for(int x:R)if(x)family=false;
 }
 if(family||familyQ(L,S))return false;
 auto step=[&](auto&&step,int k,U u)->bool{
    if(k==b.d){
        U out=0;
        for(int h=0;h<36;h++){
           int t=0,r=0;
           for(int i=0;i<9;i++){
              int x=coeff(u,13+i);
              for(int j=0;j<allcells[h][i];j++){t+=r*x;r+=x;}
           }
           t=(t*S[h]%3+3)%3;
           if(t)out=add(out,sgn(V[h],t==1?1:-1));
        }
        return !(active(b.red(out))&rm);
    }
    if(step(step,k+1,add(u,b.deps[k])))return true;
    if(u&&step(step,k+1,add(u,neg(b.deps[k]))))return true;
    if((u||k+1<b.d)&&step(step,k+1,u))return true;
    return false;
 };
 return step(step,0,0);
}
bool unit(){
 I neigh[9]={};
 for(int t=0;t<nc;t++){
    auto &c=C[t];
    for(int j=0;j<c.len;j++)for(int k=0;k<j;k++)
       neigh[c.x[j]]|=1<<c.x[k],neigh[c.x[k]]|=1<<c.x[j];
 }
 bool touches[512]={};
 for(int i=1;i<512;i++){
    int j=__builtin_ctz(i),r=i&(i-1);
    negset[i]=negset[r]^parity[j];
    touches[i]=touches[r]||(neigh[j]&i);
 }
 for(int z=-1;z<9;z++){
   U M=z<0?0:masks[z],goal=eval(M);
   I y=z<0?0:1<<z;
   for(I set=ALL^y;;set=(set-1)&(ALL^y)){
      if(touches[set|y]){
         U bits=negset[set]&~M;
         if(eval(bits)==goal){
           int rows[13]={};U J[9]={},v=0;int rank=0;
           for(int h=0;h<36;h++){
             int sign=negset[set]>>h&1?-1:1;
             U s=sgn(V[h],sign);
             if(M>>h&1){
               if(allcells[h][z]==1)v=add(v,s);
             }else{
               FOR(i,active(s))rows[i]+=coeff(s,i);
               for(int i=0;i<9;i++){
                  if(allcells[h][i])J[i]=add(J[i],sgn(s,allcells[h][i]==1?1:-1));
               }
             }
           }
           Basis b;bool exact=true;
           for(int i=0;i<13;i++){
             int a=(rows[i]/3%3+3)%3;
             if(rows[i]%3)abort();
             if(rows[i])exact=false;
             if(a)v=add(v,sgn(1ull<<i,a==1?1:-1));
           }
           for(int j=0;j<9;j++)if(j!=z)rank+=b.put(J[j]|(1ull<<(13+j)));
           U w=b.red(v);
           if(!(active(w)&rm)){
              if(z<0&&exact&&!tangent(set,b,rank))continue;
              if(z>=0&&rank==8){if(!exact3(z,set,b))continue;}else if(z>=0){
                 int a[9];for(int &x:a)x=1;
                 Chart chart{b,z,int(set),48,1};
                 if(!chart.eval(a,3))continue;
              }
              why=z<0?8:9;return true;
           }
         }
      }
      if(!set)break;
   }
 }
 return false;
}
bool read(){
 for(int i=0;i<9;i++)masks[i]=parity[i]=0;
 string s;nc=0;string alpha="ab1234567";
 for(int i=0;i<36;i++){
   if(!(cin>>s))return false;
   for(auto &x:allcells[i])x=0;
   if(s!="-")for(char c:s){
      int j=alpha.find(c);
      allcells[i][j]++;
      masks[j]|=1ull<<i;parity[j]^=1ull<<i;
   }
   if(s.size()<2)continue;
   Cell&c=C[nc++];c.v=V[i];c.len=s.size();
   for(int j=0;j<c.len;j++)c.x[j]=alpha.find(s[j]);
 }
 return true;
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);init();setup();int n=atoi(argv[1]);
 for(int z=0;z<n&&read();z++){
   H old;why=11;
   bool g=unit()||check(old,0);if(!g)why=11;
   nu[why]++;
   if(g)cout<<z+1<<"\n";
 }
 for(auto x:counters)cerr<<x<<" ";cerr<<endl;
 for(auto x:nu)cerr<<x<<" ";cerr<<" CPU "<<clock()*1e-6<<endl;
}
