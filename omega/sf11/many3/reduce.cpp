#include <cassert>
#include <charconv>
#include <iostream>
#include <fstream>
#include <string>
int main(){
    using namespace std;
    ios::sync_with_stdio(false);cin.tie(nullptr);
    ifstream status("status");assert(status);
    int board,n,cut,id=0;
    string s;
    while(status>>board>>n>>cut){
        assert(board==++id&&n>=0&&(cut==0||cut==1));
        for(int i=0;i<n;++i){
            assert(getline(cin,s));int b;
            auto [p,ec]=from_chars(s.data(),s.data()+s.size(),b);
            assert(ec==errc()&&b==board&&p<s.data()+s.size()&&*p==' ');
            if(!cut)cout<<s<<'\n';
        }
    }
    assert(id==11144&&status.eof());
    assert(!getline(cin,s)&&cin.eof()&&!cin.bad());
    cout.flush();assert(cout);
}
