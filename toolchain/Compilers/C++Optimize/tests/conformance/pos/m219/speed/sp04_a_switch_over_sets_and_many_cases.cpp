// Cases that share one place are a bit test and many cases a tree of compares: every value still goes where it went.
#include <stdio.h>
static int a(int c){ switch(c){ case 'a': case 'e': case 'i': case 'o': case 'u': return 1; case 'z': return 2; case -5: case -7: case -9: return 3; default: return 0; } }
static int b(long long c){ switch(c){ case 1: return 11; case 5: return 15; case 9: return 19; case 100: return 110; case -3: return 7; case -40: return 30; case 77: return 87; case 2000000000: return 1; case -2147483647-1: return 2; case 12: { c = 4; } case 13: return (int)c; default: return -1; } }
static int d(unsigned c){ switch(c){ case 0: case 63: case 31: return 5; case 0xffffffffu: return 6; case 0x80000000u: return 7; case 4: case 5: case 6: case 7: return 8; } return 9; }
static int e(unsigned char c){ int n=0; switch(c){ case 1: n++; case 2: n+=2; case 3: n+=4; break; case 200: case 201: case 255: n=9; break; case 7: case 8: case 9: default: n=77; } return n; }
static int f(int c){ for(int i=0;;i++){ switch(c+i){ case 3: case 4: case 5: case 6: case 7: continue; case 8: return i; case 9: c=1; break; default: if(i>40) return -i; } } }
int main(){ unsigned long long s=0; int bad=0; for(int i=-70000;i<70000;i++){ s=s*31+a(i)+b(i)*3+d((unsigned)i)*5+e((unsigned char)i)*7; if(i>-60&&i<60) s+=f(i); } 
 long long v[]={1,5,9,100,-3,-40,77,2000000000,-2147483647-1,12,13,2147483648LL,-2147483649LL,4294967297LL,0}; for(long long x:v) printf("%d ",b(x)); printf("%d %d %d %d\n",d(0xffffffffu),d(0x80000000u),d(63),d(64)); printf("%llu %d\n",s,bad); return 0; }
