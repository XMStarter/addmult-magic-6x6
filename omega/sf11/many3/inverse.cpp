#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstdint>

// Auxiliary search routine. Compute W^{-1} modulo 32749 for Dixon lifting.
constexpr uint32_t P=32749;
uint32_t powmod(uint32_t a,uint32_t k){
    uint32_t v=1;
    while(k){if(k&1)v=v*a%P;a=a*a%P;k>>=1;}
    return v;
}
extern "C" int inverse(int n, int32_t *w, double *out){
    if(n<=0||n>2500)return 0;
    int m=(2*n+15)/16*16;
    std::vector<uint32_t> b(m*n);
    for(int i=0;i<n;++i){
        auto row=b.data()+i*m;
        for(int j=0;j<n;++j)row[j]=(w[i*n+j]%int32_t(P)+P)%P;
        row[n+i]=1;
    }
    for(int i=0;i<n;++i){
        int k=i;while(k<n&&!b[k*m+i])++k;
        if(k==n)return 0;
        auto row=b.data()+m*i;
        if(k!=i)std::swap_ranges(row+i,row+m,b.data()+m*k+i);
        uint32_t c=powmod(row[i],P-2);
        for(int j=i;j<m;++j)row[j]=row[j]*c%P;
        for(int h=0;h<n;++h){
            if(i==h)continue;
            auto to=b.data()+h*m;
            if(!to[i])continue;
            uint32_t t=P-to[i];
            #pragma omp simd
            for(int j=i;j<m;++j)to[j]=(to[j]+t*row[j])%P;
        }
    }
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)out[i*n+j]=b[m*i+n+j];
    return 1;
}
