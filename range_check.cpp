// Independent reimplementation of the finite check (non-bipartite case, minimum degree >= d+1, d = k), written without the code of verify_range.cpp.
// Usage: range_check dmin dmax [extra] [x]  -> 2d+1 <= n <= 4d+extra; a 4th argument also compares the fast and brute-force progression minima.
// Scale S=10^16, reciprocals rounded down, B_d rounded up: "bound > B" is a proved inequality.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std; typedef long long ll;
static const ll S=10000000000000000LL;
static ll w0[2000];
// least new cost of a progression of d terms (difference 1 or 2) inside [3,hi], with weights w (0 if already counted)
static ll minAP(const ll*w,int hi,int d){ ll best=-1;
  for(int h=1;h<=2;h++){ int span=h*(d-1);
    for(int a=3;a+span<=hi;a++){ ll t=0; for(int i=0;i<d;i++) t+=w[a+h*i]; if(best<0||t<best) best=t; } }
  return best<0?0:best; }
// fast version with sliding windows
static ll minAPfast(const ll*w,int hi,int d){ ll best=-1;
  { ll t=0; for(int l=3;l<=hi;l++){ t+=w[l]; if(l-d>=3) t-=w[l-d]; if(l>=d+2 && (best<0||t<best)) best=t; } }
  for(int par=0;par<2;par++){ ll t=0; int c=0; int first=(3%2==par)?3:4;
    for(int l=first;l<=hi;l+=2){ t+=w[l]; c++; if(c>d) t-=w[l-2*d]; if(c>=d && (best<0||t<best)) best=t; } }
  return best<0?0:best; }
int main(int argc,char**argv){ int d0=atoi(argv[1]),d1=atoi(argv[2]),ext=argc>3?atoi(argv[3]):1; bool chk=argc>4;
 ll nesc=0,n2=0,n3=0,fal=0,mm=-1; int md=0,mn=0;
 for(int d=d0;d<=d1;d++){ ll B=0; for(int j=2;j<=d;j++) B+=S/(2*j)+1;
  for(int n=2*d+1;n<=4*d+ext;n++){ ll e=(ll)d*(n-d); int p0=(d+1)/2+1;
   bool c4 = 2*e*(2*e-n) > (ll)n*n*(n-1);
   auto Pt=[&](int t)->int{ ll num=6*e-(ll)n*n-2LL*t*n; ll c = num>0 ? (num+n-1)/n : -((-num)/n); return (int)min<ll>(p0,c); };
   vector<pair<vector<char>,int>> esc; // (K, t) ; t=-g for triangle-free
   for(int g=5;(ll)g*(d+1)<=2LL*n;g+=2){ vector<char>K(n+1,0); if(c4)K[4]=1; for(int j=2;j<=Pt(0);j++) if(2*j<=n)K[2*j]=1; K[g]=1; esc.push_back({K,-g}); }
   for(int t=0;;t++){ vector<char>K(n+1,0); K[3]=1; if(c4)K[4]=1; for(int j=2;j<=Pt(t);j++) if(2*j<=n)K[2*j]=1; ll so=0;
     for(int l=3;l<=t+2&&l<=n;l++){K[l]=1; so+=S/l;} esc.push_back({K,t}); if(so>B||t+2>=n) break; }
   for(auto&E:esc){ nesc++; vector<char>&K=E.first; int t=E.second; ll base=0; for(int l=3;l<=n;l++){ w0[l]=K[l]?0:S/l; if(K[l]) base+=S/l; }
     ll v1=base+minAPfast(w0,n,d); if(chk && minAPfast(w0,n,d)!=minAP(w0,n,d)){printf("AP mismatch d=%d n=%d\n",d,n);}
     if(v1>B){ if(mm<0||v1-B<mm){mm=v1-B;md=d;mn=n;} continue; }
     auto lev2=[&](vector<char>&KK)->ll{ ll best=-1; ll bs=0; for(int l=3;l<=n;l++) if(KK[l]) bs+=S/l;
       vector<ll> w(n+1),am;
       for(int L=d+2;L<=n;L++){ ll r=n-L; ll m=e-r*(L/2)-r*(r-1)/2-L; ll s= m>0 ? (m+L-1)/L : 0;
         for(int h=1;h<=2;h++) for(int a=3;a+h*(d-1)<=L;a++){
           for(int l=3;l<=n;l++) w[l]=KK[l]?0:S/l; ll c=0;
           for(int i=0;i<d;i++){ c+=w[a+h*i]; w[a+h*i]=0; } c+=w[L]; w[L]=0;
           am.clear(); for(int i=2;2*i<=L;i++){ int x=i+1,y=L-i+1; am.push_back(x==y? w[x] : w[x]+w[y]); }
           ll k=min<ll>(s,(ll)am.size()); if(k>0){ nth_element(am.begin(),am.begin()+(k-1),am.end()); for(ll q=0;q<k;q++) c+=am[q]; }
           if(best<0||c<best) best=c; } }
       return bs+(best<0?0:best); };
     ll v2=lev2(K); n2++;
     if(v2>B){ printf("L2 d=%d n=%d (4d%+d) %s%d margin %.5f\n",d,n,n-4*d,t<0?"g=":"t=",t<0?-t:t,(double)(v2-B)/S); continue; }
     if(t>=2&&d>=8&&4LL*(d-2)>n-d-2) K[5]=1; if(t>=3&&d>=12&&4LL*(d-3)>n-d-2) K[6]=1; ll v3=lev2(K); n3++;
     if(v3>B) printf("L3 d=%d n=%d (4d%+d) %s%d margin %.5f\n",d,n,n-4*d,t<0?"g=":"t=",t<0?-t:t,(double)(v3-B)/S);
     else { fal++; printf("FAIL d=%d n=%d (4d%+d) %s%d short by %.5f\n",d,n,n-4*d,t<0?"g=":"t=",t<0?-t:t,(double)(B-v3)/S); } } } }
 printf("SUMMARY d=%d..%d n<=4d%+d scenarios=%lld level2=%lld level3=%lld FAILURES=%lld least level-1 margin=%.6f at (%d,%d)\n",d0,d1,ext,nesc,n2,n3,fal,(double)mm/S,md,mn); }
