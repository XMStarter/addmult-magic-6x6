#include <cstdio>
#include <cassert>
#include <algorithm>
#include <cstring>
#include <ctime>
#include <cstdint>
using namespace std;
using Z=__uint128_t;
int main(){
 char alphabet[]="ab1234567", word[64];
 int n=0,ones=0,longest=0;
 Z expected=0;
 for(int i=0;i<9;i++)expected+=Z(i<2?2:1)<<(8*i);
 while(scanf("%63s",word)==1){
    Z cells[36],lines[14]={};
    for(int h=0;h<36;h++){
      if(h)assert(scanf("%63s",word)==1);
      Z value=0;
      if(!strcmp(word,"-"))ones++;
      else{
       int l=strlen(word);assert(l>0&&l<=7);longest=max(l,longest);
       for(int j=0;j<l;j++){
        const char*p=strchr(alphabet,word[j]);assert(p);
        value+=Z(1)<<(8*(p-alphabet));
       }
      }
      int r=h/6,c=h%6;
      cells[h]=value;
      lines[r]+=value;lines[6+c]+=value;
      if(r==c)lines[12]+=value;
      if(r+c==5)lines[13]+=value;
    }
    sort(cells,cells+36);for(int i=1;i<36;i++)assert(cells[i]!=cells[i-1]);
    for(Z mask:lines)assert(mask==expected);
    n++;
 }
 assert(n==301225);
 printf("count %d with_one %d longest %d cpu %.3f\n",n,ones,longest,clock()*1.0/CLOCKS_PER_SEC);
}
