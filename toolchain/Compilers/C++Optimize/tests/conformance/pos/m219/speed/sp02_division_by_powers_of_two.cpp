#include <cstdio>
#include <string>
#include <vector>
#include <climits>
typedef long long L; typedef unsigned long long U;
struct N { int v; N(int x=0):v(x){} N(const N&o):v(o.v+1000){} N&operator=(const N&o){v=o.v+10;return *this;} ~N(){} };
// A 64-bit or 32-bit division by a constant power of two is shifts, a negative number rounded toward zero.
template<int K> U sd(L x){ return (U)(x/(1LL<<K))*7 + (U)(x%(1LL<<K)); }
template<int K> U ud(U x){ return (x/(1ULL<<K))*7 + x%(1ULL<<K); }
template<int K> int si(int x){ return (x/(1<<K)) ^ x%(1<<K); }
int main(){ L v[]={0,1,-1,2,-2,3,-3,1023,-1023,1024,-1024,1025,-1025,LLONG_MAX,LLONG_MIN,LLONG_MIN+1,2147483648LL,-2147483649LL,123456789012345LL,-123456789012345LL}; U h=0;
 for(L x:v){ h=h*31+sd<1>(x)+sd<2>(x)*3+sd<10>(x)*5+sd<30>(x)+sd<31>(x)*11+sd<40>(x); h=h*31+ud<1>(x)+ud<2>(x)*3+ud<10>(x)*5+ud<30>(x)+ud<31>(x)*7+ud<63>(x); h=h*31+(U)si<1>((int)x)+(U)si<4>((int)x)*3+(U)si<30>((int)x); h=h*31+(U)(x/10)+(U)x/10+(U)(x%1000003)+(U)x%7; }
 printf("%llx\n",h);
 std::string s; for(int i=0;i<100;i++){ s.push_back((char)('a'+i%26)); if(i%7==0) s+='-'; if(s.size()!=s.length()||s.c_str()[s.size()]) printf("bad\n"); } printf("%s\n",s.c_str());
 std::vector<int> a; for(int i=0;i<10;i++) a.push_back(i); int m[]={100,101,102}; a.insert(a.begin()+4,m,m+3); a.insert(a.end(),m,m+2); a.insert(a.begin(),m,m); a.insert(a.begin(),m,m+3); for(int x:a) printf("%d ",x);
 std::vector<N> b; b.reserve(20); for(int i=0;i<5;i++) b.push_back(N(i)); N q[2]={7,8}; b.insert(b.begin()+2,q,q+2); puts(""); for(std::size_t i=0;i<b.size();i++) printf("%d ",b[i].v%10); puts(""); return 0; }
