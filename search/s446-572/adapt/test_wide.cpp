// Control problem for the combinatorial part. The numbers serve only as labels here.
// The input is 14 lines for which an arrangement is known to exist.
#define main enumeration_main
#include "sum.cpp"
#undef main
int main(int argc,char**argv){
 assert(argc==2);
 int seed=atoi(argv[1]);mt19937 gen(seed);
 S=400;M=240;
 vector<int> v(36);iota(v.begin(),v.end(),1);
 shuffle(v.begin(),v.end(),gen);
 v[seed%36]=240;
 vector<Line> a(14);
 for(int i=0;i<6;i++)for(int j=0;j<6;j++){
  int x=v[6*i+j];a[i].a[j]=a[6+j].a[i]=x;
  if(i==j)a[12].a[i]=x;
  if(i+j==5)a[13].a[i]=x;
 }
 for(auto&r:a)sort(r.a,r.a+6);
 shuffle(a.begin(),a.end(),gen);
 for(auto l:a){for(int x:l.a)cerr<<x<<" ";cerr<<"\n";}
 // Imitate groups of various sizes in which the index of the maximum exceeds 128.
 vector<int> extra(180); iota(extra.begin(),extra.end(),40);
 for(int j=0;j<(seed%4)*512+20;j++){
    shuffle(extra.begin(),extra.end(),gen);
    Line t; copy_n(extra.begin(),6,t.a);sort(t.a,t.a+6);a.push_back(t);
 }
 shuffle(a.begin(),a.end(),gen);
 solve(0,a);
 return 1;
}
