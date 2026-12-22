#include <random>
static int trial_pivot=-1,trial_size=-1;
#define main search_main
#include "sum.cpp"
#undef main
#define main real_main
#include "real.inc"
#undef main
#define main synthetic_main
#include "synthetic.inc"
#undef main
int main(int argc,char **argv){
 if(argc>=2&&string(argv[1])=="real")return real_main(argc-1,argv+1);
 if(argc>=2&&string(argv[1])=="raw"){
    int n;assert(cin>>n);assert(n>=14&&n<=8192);
    S=560;M=240;
    vector<Line>a(n);
    for(auto&line:a){
       int prev=0;
       for(int&x:line.a){assert(cin>>x);assert(prev<x&&x<=560);prev=x;}
    }
    solve(0,a);
    assert(!leaves||!calls||(trial_pivot>0&&pivot[id[trial_pivot]]));
    return 0;
 }
 return synthetic_main(argc,argv);
}
