// Finite check (integer arithmetic, conservative rounding) of the non-bipartite case with minimum degree >= d+1 (here d = k).
// Compile: c++ -O2 -o verify_range verify_range.cpp.  Usage: verify_range dmin dmax [extra]  -> checks 2d+1 <= n <= 4d+extra (default extra=1)
// For each (d,n) and each scenario K (lengths that G certainly contains) it computes a lower bound for s(G):
//   level 1: K + min over progressions (d terms, difference 1 or 2, inside [3,n]) of what they add            [Gao-Huo-Liu-Ma]
//   level 2: also, for each circumference L in [d+2,n], L itself and the s cheapest chord distances            [chord lemma]
//   level 3: also C5 if t>=2 and d>=8, C6 if t>=3 and d>=12                                                    [local lemma]
// Reciprocals are rounded down and B_d up, so "bound > B_d" is a proved inequality.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <string>
using namespace std; typedef long long ll; typedef vector<char> V;
static const ll S=1000000000000000LL; // 1e15
static ll inv(int l){return S/l;}
static ll suma(const V&K,int n){ll t=0;for(int l=3;l<=n;l++)if(K[l])t+=inv(l);return t;}
static ll nivel1(const V&K,int n,int d){vector<ll>p1(n+3,0),p2(n+3,0);for(int l=3;l<=n;l++){ll w=K[l]?0:inv(l);p1[l]=p1[l-1]+w;p2[l]=p2[l-2]+w;}
  ll b=4*S;for(int a=3;a+d-1<=n;a++)b=min(b,p1[a+d-1]-p1[a-1]);for(int a=3;a+2*(d-1)<=n;a++)b=min(b,p2[a+2*(d-1)]-p2[a-2]);return suma(K,n)+b;}
static ll nivel2(const V&K,int n,int d,ll e){ll b=4*S;vector<ll>q(n+3),w;
  for(int L=d+2;L<=n;L++){ll r=n-L,m=e-r*(L/2)-r*(r-1)/2-L;int s=m>0?(int)((m+L-1)/L):0;
    for(int h=1;h<=2;h++)for(int a=3;a+h*(d-1)<=L;a++){ll t=0;for(int l=3;l<=n;l++)q[l]=K[l]?0:inv(l);
      for(int i=0;i<d;i++){t+=q[a+h*i];q[a+h*i]=0;} t+=q[L];q[L]=0;w.clear();
      for(int i=2;i<=L/2;i++)w.push_back(i+1!=L-i+1?q[i+1]+q[L-i+1]:q[i+1]);
      sort(w.begin(),w.end());for(int i=0;i<s&&i<(int)w.size();i++)t+=w[i];b=min(b,t);}}
  return suma(K,n)+b;}
int main(int c,char**v){int d0=atoi(v[1]),d1=atoi(v[2]),sum=c>3?atoi(v[3]):1;ll casos=0,n2=0,n3=0,fallos=0;ll mg=4*S;int gd=0,gn=0;
 for(int d=d0;d<=d1;d++){ll B=0;for(int j=2;j<=d;j++)B+=S/(2*j)+1;
  for(int n=2*d+1;n<=4*d+sum;n++){ll e=(ll)d*(n-d);int p0=(d+1)/2+1;
   // C4: sum of binom(degree,2) >= e(2e/n - 1) > n(n-1)/2
   bool c4=2*e*(2*e-n)>(ll)n*n*(n-1);
   if(!c4){printf("C4 NOT guaranteed d=%d n=%d\n",d,n);}
   auto P=[&](int t){ll num=6*e-(ll)n*n-2LL*t*n;return (int)min<ll>(p0,num>0?(num+n-1)/n:0);};
   auto prueba=[&](V K,int t,string nom){casos++;ll s=nivel1(K,n,d);if(s>B){if(s-B<mg)mg=s-B,gd=d,gn=n;return;}
     s=nivel2(K,n,d,e);n2++;if(s>B){printf("level 2: d=%d n=%d (4d%+d) %s margin %.5f\n",d,n,n-4*d,nom.c_str(),double(s-B)/S);return;}
     if(t>=2&&d>=8)K[5]=1;if(t>=3&&d>=12)K[6]=1;s=nivel2(K,n,d,e);n3++;
     if(s>B)printf("level 3: d=%d n=%d (4d%+d) %s margin %.5f\n",d,n,n-4*d,nom.c_str(),double(s-B)/S);
     else{fallos++;printf("FAIL: d=%d n=%d (4d%+d) %s %.5f\n",d,n,n-4*d,nom.c_str(),double(s-B)/S);}};
   for(int g=5;g*(d+1)<=2*n;g+=2){V K(n+3,0);if(c4)K[4]=1;for(int j=2;j<=P(0);j++)K[2*j]=1;K[g]=1;prueba(K,0,"triangle-free g="+to_string(g));}
   for(int t=0;t<=n-2;t++){V K(n+3,0);K[3]=1;if(c4)K[4]=1;for(int j=2;j<=P(t);j++)K[2*j]=1;for(int l=3;l<=t+2&&l<=n;l++)K[l]=1;
     ll solo=0;for(int l=3;l<=t+2&&l<=n;l++)solo+=inv(l);prueba(K,t,"t="+to_string(t)+" P="+to_string(P(t)));if(solo>B)break;}}}
 printf("d=%d..%d, 2d+1<=n<=4d%+d: scenarios=%lld, needing level 2=%lld, needing level 3=%lld, FAILURES=%lld, least level-1 margin=%.6f at (d,n)=(%d,%d)\n",d0,d1,sum,casos,n2,n3,fallos,double(mg)/S,gd,gn);}
