# Third implementation, standard library only. Usage: python3 verify_range.py dmin dmax extra.
# Reciprocals truncated to 30 digits (conservative) and B_d exact in fractions.
import sys
from fractions import Fraction as F
from math import ceil
dmin,dmax,extra=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3])
def aps(d,L):
    for h in (1,2):
        for a in range(3,L-h*(d-1)+1): yield range(a,a+h*d,h)
N=10**30
def nivel1(K,n,d):
    w=[0 if (l<3 or l in K) else N//l for l in range(n+1)]; m=None
    for h in (1,2):
        for r in range(h):
            idx=[l for l in range(3,n+1) if l%h==r%h]; t=0
            for i,l in enumerate(idx):          # sliding window of d terms
                t+=w[l]
                if i>=d: t-=w[idx[i-d]]
                if i>=d-1 and (m is None or t<m): m=t
    return F(m+sum(N//l for l in K),N)
def nivel2(K,n,d,e):
    f=lambda l: N//l
    best=None
    for L in range(d+2,n+1):
        r=n-L; m=F(e-r*(L//2)-r*(r-1)//2-L,L); s=max(0,ceil(m))
        for A in aps(d,L):
            U=set(K)|set(A)|{L}; w=sorted(sum(f(x) for x in {i+1,L-i+1} if x not in U) for i in range(2,L//2+1))
            t=sum(f(l) for l in U)+sum(w[:s])
            if best is None or t<best: best=t
    return F(best,N)
fallos=0; usados={2:[],3:[]}; mg=9
for d in range(dmin,dmax+1):
    B=sum(F(1,2*j) for j in range(2,d+1))
    for n in range(2*d+1,4*d+extra+1):
        e=d*(n-d); q=F(6*e,n)-n; p0=(d+3)//2
        assert F(2*e,1)*(F(2*e,n)-1) > n*(n-1)   # C4
        ev=lambda t:{4}|{2*j for j in range(2,min(p0,ceil(q-2*t))+1)}
        esc=[('g=%d'%g,0,ev(0)|{g}) for g in range(5,n+1,2) if g*(d+1)<=2*n]
        t=0
        while True:
            S=set(range(3,t+3))|{3}; esc.append(('t=%d'%t,t,ev(t)|S))
            if sum(F(1,l) for l in S)>B or t>n-2: break
            t+=1
        for nom,t,K in esc:
            x=nivel1(K,n,d)-B
            if x>0: mg=min(mg,x); continue
            if nivel2(K,n,d,e)>B: usados[2].append((d,n,nom)); continue
            if t>=2 and d>=8: K=K|{5}
            if t>=3 and d>=12: K=K|{6}
            if nivel2(K,n,d,e)>B: usados[3].append((d,n,nom))
            else: fallos+=1; print('FAIL',d,n,nom)
print('d=%d..%d n<=4d%+d level2=%d level3=%s FAILURES=%d least level-1 margin=%.6f'%(dmin,dmax,extra,len(usados[2]),usados[3],fallos,mg))
print('least n-4d needing level 2:',min([n-4*d for d,n,_ in usados[2]+usados[3]],default=None))
