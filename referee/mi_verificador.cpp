// Verificador independiente del arbitro (escrito desde el texto de paper.tex, sin mirar el codigo del autor).
// Aritmetica: enteros de 128 bits escalados por SC=10^24.
//   cota inferior de 1/l : floor(SC/l);  cota superior de B_k : sum ceil(SC/(2j)).
// Uso: ./mi_verificador kmin kmax extra [flags]
//   extra: n recorre [2k+1, 4k+1+extra]
//   flags (cadena): 'n' sin lema local (nivel 3), 'c' sin cuerdas (nivel 2), 'v' verboso
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
typedef __int128 I;
typedef long long ll;
static I SC;
static I lo(ll l){ return SC / l; }
static I hi(ll l){ return (SC + l - 1) / l; }
static double D(I x){ return (double)x / 1e24; }
static ll cdiv(ll a, ll b){ // ceil(a/b), b>0
  if (a >= 0) return (a + b - 1) / b; else return -((-a) / b);
}
struct Res { I best; ll L; ll a; int h; };
int kk, nn; ll ee; I Bhi;
// minimo sobre progresiones Lambda subset [3,M] de k terminos y diferencia 1 o 2 de sum_{Lambda \ inK} lo
static I minLambda(const std::vector<char>& inK, int M, ll* ba, int* bh){
  std::vector<I> w(M+1,0), p1(M+1,0), p2(M+1,0);
  for(int l=1;l<=M;l++) w[l] = inK[l] ? 0 : lo(l);
  for(int l=1;l<=M;l++){ p1[l]=p1[l-1]+w[l]; p2[l]=w[l]+(l>=2?p2[l-2]:0); }
  I best = -1; int k=kk;
  for(int a=3; a+k-1<=M; a++){ I s=p1[a+k-1]-p1[a-1]; if(best<0||s<best){best=s; if(ba){*ba=a;*bh=1;}} }
  for(int a=3; a+2*(k-1)<=M; a++){ I s=p2[a+2*(k-1)]-(a>=2?p2[a-2]:0); if(best<0||s<best){best=s; if(ba){*ba=a;*bh=2;}} }
  return best; // -1 si no hay progresion (no deberia ocurrir con M>=k+2)
}
// nivel 2: minimo sobre L en [k+2,n] y Lambda subset [3,L]
static I level2(const std::vector<char>& inK0, ll* bestL, bool nochords){
  int k=kk, n=nn; I best=-1;
  std::vector<char> U(n+2);
  std::vector<I> vals;
  for(int L=k+2; L<=n; L++){
    ll r=n-L; ll m = ee - r*(L/2) - r*(r-1)/2 - L; ll c = m>0 ? cdiv(m,L) : 0;
    if(nochords) c=0;
    for(int h=1;h<=2;h++) for(int a=3; a+(ll)h*(k-1)<=L; a++){
      for(int l=0;l<=n+1;l++) U[l]=inK0[l];
      for(int j=0;j<k;j++) U[a+h*j]=1;
      U[L]=1;
      I base=0; for(int l=3;l<=n;l++) if(U[l]) base+=lo(l);
      vals.clear();
      for(int i=2; 2*i<=L; i++){
        int x=i+1, y=L-i+1; I s=0;
        if(!U[x]) s+=lo(x);
        if(y!=x && !U[y]) s+=lo(y);
        vals.push_back(s);
      }
      ll cc=c; if(cc>(ll)vals.size()) cc=vals.size(); // conservador: si c excede, se suman todos
      if(cc>0){ std::partial_sort(vals.begin(), vals.begin()+cc, vals.end()); for(ll q=0;q<cc;q++) base+=vals[q]; }
      if(best<0||base<best){best=base; if(bestL)*bestL=L;}
    }
  }
  return best;
}
int main(int argc,char**argv){
  SC=1; for(int i=0;i<24;i++) SC*=10;
  int kmin=atoi(argv[1]), kmax=atoi(argv[2]), extra=atoi(argv[3]);
  const char* fl = argc>4? argv[4] : "";
  bool nolocal=strchr(fl,'n'), nochords=strchr(fl,'c'), verb=strchr(fl,'v');
  ll scen=0, scenIncl=0, nl2=0, nl3=0, fails=0; double minmarg=1e9; int mk=0,mn=0;
  ll c4bad=0; ll vacuous=0;
  for(int k=kmin;k<=kmax;k++){
    kk=k; Bhi=0; for(int j=2;j<=k;j++) Bhi+=hi(2*j);
    for(int n=2*k+1;n<=4*k+1+extra;n++){
      nn=n; ee=(ll)k*(n-k);
      bool feas = (ll)n*(k+1) <= 2*ee; if(!feas) vacuous++;
      // Lema C4
      bool c4 = ((ll)k*(k+1) > n-1) || ( (I)2*ee*(2*ee-n) > (I)n*n*(n-1) );
      if(!c4){ c4bad++; printf("C4 no garantizado k=%d n=%d\n",k,n); }
      ll p0 = (k+1)/2 + 1;
      auto P = [&](ll t){ ll c = cdiv(6*ee - (ll)n*n - 2*t*n, n); return std::min(p0,c); };
      // lista de escenarios
      struct Sc { int caso; ll par; std::vector<char> K; };
      std::vector<Sc> lista;
      // caso A
      for(ll g=5; g*(k+1) <= 2*n; g+=2){
        Sc s; s.caso=0; s.par=g; s.K.assign(n+2,0);
        s.K[4]=1; for(ll j=2;j<=P(0);j++) if(2*j<=n) s.K[2*j]=1; if(g<=n) s.K[g]=1;
        lista.push_back(s);
      }
      // caso B
      for(ll t=0;;t++){
        I fan=0; for(ll l=3;l<=t+2;l++) fan+=lo(l);
        if(fan>Bhi){ scenIncl++; break; }
        Sc s; s.caso=1; s.par=t; s.K.assign(n+2,0);
        s.K[3]=1; s.K[4]=1; for(ll j=2;j<=P(t);j++) if(2*j<=n) s.K[2*j]=1;
        for(ll l=3;l<=t+2 && l<=n;l++) s.K[l]=1;
        lista.push_back(s);
      }
      for(auto& s: lista){
        scen++; scenIncl++;
        I sumK=0; for(int l=3;l<=n;l++) if(s.K[l]) sumK+=lo(l);
        ll ba; int bh;
        I m1 = minLambda(s.K, n, &ba, &bh);
        I b1 = sumK + m1;
        if(b1 > Bhi){ double mg=D(b1-Bhi); if(mg<minmarg){minmarg=mg;mk=k;mn=n;} continue; }
        nl2++;
        ll bL;
        I b2 = level2(s.K, &bL, nochords);
        if(b2 > Bhi){ if(verb) printf("L2 k=%d n=%d (4k%+d) %s=%lld P=%lld margen %.5f\n",k,n,n-4*k,s.caso?"t":"g",s.par,s.caso?P(s.par):P(0),D(b2-Bhi)); continue; }
        nl3++;
        std::vector<char> K3=s.K; bool added=false;
        if(!nolocal && s.caso==1){
          if(s.par>=2 && k>=8){ if(5<=n){K3[5]=1; added=true;} }
          if(s.par>=3 && k>=12){ if(6<=n){K3[6]=1; added=true;} }
        }
        I b3 = added ? level2(K3, &bL, nochords) : b2;
        if(b3 > Bhi){ printf("L3 k=%d n=%d (4k%+d) %s=%lld margen %.5f\n",k,n,n-4*k,s.caso?"t":"g",s.par,D(b3-Bhi)); continue; }
        fails++;
        printf("FALLO k=%d n=%d (4k%+d) %s=%lld P=%lld falta %.5f (Lstar=%lld) feas=%d\n",k,n,n-4*k,s.caso?"t":"g",s.par,s.caso?P(s.par):P(0),D(Bhi-b3),bL,(int)feas);
      }
    }
  }
  printf("RESUMEN k=%d..%d extra=%d flags=%s escenarios=%lld (contando t de parada: %lld) nivel2=%lld nivel3=%lld FALLOS=%lld margen1 min=%.6f en (%d,%d) C4malos=%lld nvacuos=%lld\n",
    kmin,kmax,extra,fl,scen,scenIncl,nl2,nl3,fails,minmarg,mk,mn,c4bad,vacuous);
}
