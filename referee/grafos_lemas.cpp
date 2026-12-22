// Comprobacion empirica de los lemas y del teorema en grafos pequenos (entrada graph6 por stdin, p.ej. de geng).
// Uso: geng ... | ./grafos_lemas k modo     modo=0: teorema (s>=B_k, igualdad solo K_{k,n-k});  modo=1: (*) + lemas (delta>=k+1, e=k(n-k))
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
typedef unsigned long long u64; typedef long long ll;
int n; unsigned adj[32];
static bool readg6(const char* s){ n = s[0]-63; int bit=0; const char* p=s+1; memset(adj,0,sizeof adj);
  int k=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=(k/6), off=5-(k%6); int v=(p[byte]-63)>>off &1; if(v){adj[i]|=1u<<j; adj[j]|=1u<<i;} k++; } return true; }
static u64 spectrum(){ // bit l = hay ciclo de longitud l
  u64 C=0; std::vector<unsigned> reach(1u<<n);
  for(int s=0;s<n;s++){
    unsigned hiMask = ((1u<<n)-1) & ~((1u<<(s+1))-1); // vertices > s
    // mascaras: subconjuntos de hiMask, unidos con {s}; indexamos por el subconjunto de hiMask desplazado
    int m = n-1-s; unsigned tot=1u<<m;
    for(unsigned x=0;x<tot;x++) reach[x]=0;
    // vertice s -> bit 0 en el sistema desplazado no existe; representamos alcance sobre vertices originales
    // estado x (subconjunto de vertices >s, desplazado) : reach = vertices finales v (>s) de caminos s->v que cubren exactamente x
    unsigned Ns = adj[s] & hiMask;
    for(unsigned b=Ns;b;b&=b-1){ int v=__builtin_ctz(b); reach[1u<<(v-s-1)] |= 1u<<v; }
    for(unsigned x=1;x<tot;x++){ unsigned R=reach[x]; if(!R) continue;
      int len = __builtin_popcount(x)+1; // vertices del camino
      if(len>=3 && (R & Ns)) C |= 1ULL<<len;
      unsigned full = x<<(s+1); unsigned ext=0;
      for(unsigned b=R;b;b&=b-1) ext |= adj[__builtin_ctz(b)];
      ext &= hiMask & ~full;
      for(unsigned b=ext;b;b&=b-1){ int u=__builtin_ctz(b); reach[x | (1u<<(u-s-1))] |= 1u<<u; }
    }
  }
  return C; }
static bool bipartite(){ int col[32]; for(int i=0;i<n;i++) col[i]=-1;
  for(int s=0;s<n;s++) if(col[s]<0){ col[s]=0; int st[32],sp=0; st[sp++]=s; while(sp){int v=st[--sp]; for(unsigned b=adj[v];b;b&=b-1){int u=__builtin_ctz(b); if(col[u]<0){col[u]=col[v]^1; st[sp++]=u;} else if(col[u]==col[v]) return false;}}}
  return true; }
static ll cdiv(ll a, ll b){ return a>=0 ? (a+b-1)/b : -((-a)/b); }
int main(int argc,char**argv){ int k=atoi(argv[1]); int modo=atoi(argv[2]);
  const ll LCM = 720720LL*17*19*23; // multiplo de 1..24 salvo potencias altas; suficiente para n<=13 y 2k<=26 -> usamos lcm(1..26)
  // lcm(1..26) = 26771144400
  const ll D = 26771144400LL;
  ll Bk=0; for(int j=2;j<=k;j++) Bk += D/(2*j);
  char line[512]; ll cnt=0, viol=0, eqK=0, below=0; ll stat_tf=0, stat_tri=0, stat_bip=0;
  while(fgets(line,sizeof line,stdin)){ int L=strlen(line); while(L&&(line[L-1]=='\n'||line[L-1]=='\r')) line[--L]=0; if(!L) continue;
    readg6(line); cnt++;
    ll e=0; int deg[32]; for(int i=0;i<n;i++){deg[i]=__builtin_popcount(adj[i]); e+=deg[i];} e/=2;
    u64 C=spectrum(); ll s=0; for(int l=3;l<=n;l++) if(C>>l&1) s+=D/l;
    bool bip=bipartite();
    if(modo==0){
      if(s<Bk){ below++; printf("CONTRAEJEMPLO %s\n",line); }
      if(s==Bk){ // debe ser K_{k,n-k}
        bool isK=false; if(bip && e==(ll)k*(n-k)){ int cntA=0; for(int i=0;i<n;i++) if(deg[i]==n-k) cntA++; isK = (cntA==k) || (2*k==n && cntA==n); }
        if(!isK){ viol++; printf("IGUALDAD NO K %s\n",line);} else eqK++; }
      continue; }
    // modo 1: (*)
    if(!(s>Bk)){ viol++; printf("(*) falla: s<=B_k %s\n",line); }
    auto has=[&](int l){ return l>=3 && l<=n && (C>>l&1); };
    if(bip){ stat_bip++; for(int j=2;j<=k+1;j++) if(!has(2*j)){viol++; printf("Lema bip falla 2j=%d %s\n",2*j,line);} continue; }
    bool tri=has(3); if(tri) stat_tri++; else stat_tf++;
    if(k>=3 && !has(4)){viol++; printf("Lema C4 falla %s\n",line);}
    // Lema odd
    if(!tri){ int g=0; for(int l=3;l<=n;l+=2) if(has(l)){g=l;break;} if(g==0||(ll)g*(k+1)>2*n){viol++; printf("Lema odd falla g=%d %s\n",g,line);} }
    // Lema ap
    bool ap=false; for(int h=1;h<=2&&!ap;h++) for(int a=3;a+h*(k-1)<=n&&!ap;a++){ bool ok=true; for(int i=0;i<k;i++) if(!has(a+h*i)){ok=false;break;} if(ok) ap=true; }
    if(!ap){viol++; printf("Lema ap falla %s\n",line);}
    // Lema chords
    { int Lc=0; for(int l=n;l>=3;l--) if(has(l)){Lc=l;break;} if(Lc<k+2){viol++; printf("circunferencia < k+2 %s\n",line);} 
      ll r=n-Lc; ll m=e-r*(Lc/2)-r*(r-1)/2-Lc; ll c=m>0?cdiv(m,Lc):0; ll num=0; for(int i=2;2*i<=Lc;i++) if(has(i+1)&&has(Lc-i+1)) num++;
      if(num<c){viol++; printf("Lema chords falla c=%lld num=%lld %s\n",c,num,line);} }
    // Lema even + fan, para TODO v con 2A_v+D_v >= 6e/n
    ll p0=(k+1)/2+1; int nv=0;
    for(int v=0;v<n;v++){ ll Dv=deg[v]; ll sumDu=0; for(unsigned b=adj[v];b;b&=b-1) sumDu+=deg[__builtin_ctz(b)];
      // 2A_v + D_v >= 6e/n  <=>  n(2 sumDu + Dv^2) >= 6 e Dv
      if((ll)n*(2*sumDu+Dv*Dv) < 6*e*Dv) continue; nv++;
      ll eN=0; for(unsigned b=adj[v];b;b&=b-1) eN+=__builtin_popcount(adj[__builtin_ctz(b)]&adj[v]); // = 2 e(G[N(v)])
      ll t=cdiv(eN,Dv); // ceil(T_v), T_v = 2e(N)/D_v
      ll P=std::min(p0,cdiv(6*e-(ll)n*n-2*t*n,n));
      for(ll j=2;j<=P;j++) if(!has(2*j)){viol++; printf("Lema even falla v=%d t=%lld P=%lld 2j=%lld %s\n",v,t,P,2*j,line);}
      for(ll l=3;l<=t+2;l++) if(!has(l)){viol++; printf("Lema fan falla v=%d t=%lld l=%lld %s\n",v,t,l,line);}
    }
    if(nv==0){viol++; printf("ningun v con 2A+D>=6e/n %s\n",line);}
  }
  if(modo==0) printf("k=%d grafos=%lld por_debajo=%lld igualdades_K=%lld igualdades_no_K=%lld\n",k,cnt,below,eqK,viol);
  else printf("k=%d grafos=%lld bip=%lld sin_triangulo=%lld con_triangulo=%lld VIOLACIONES=%lld\n",k,cnt,stat_bip,stat_tf,stat_tri,viol);
}
