# Recalculo en fracciones exactas de los escenarios mas ajustados (independiente de los programas C++).
from fractions import Fraction as F
from math import ceil
def B(k): return sum(F(1,2*j) for j in range(2,k+1))
def cdiv(a,b): return -((-a)//b)
def K_of(k,n,case,par,extra=()):
    e=k*(n-k); p0=(k+1)//2+1
    P=lambda t: min(p0, cdiv(6*e-n*n-2*t*n, n))
    if case=='A': K={4}|{2*j for j in range(2,P(0)+1)}|{par}
    else: K={3,4}|{2*j for j in range(2,P(par)+1)}|set(range(3,par+3))
    return K|set(extra)
def aps(k,M):
    for h in (1,2):
        for a in range(3,M-h*(k-1)+1): yield [a+h*i for i in range(k)]
def lvl1(k,n,K):
    base=sum(F(1,l) for l in K)
    return base+min(sum(F(1,l) for l in A if l not in K) for A in aps(k,n))
def lvl2(k,n,K):
    e=k*(n-k); best=None
    for L in range(k+2,n+1):
        r=n-L; m=e-r*(L//2)-r*(r-1)//2-L; c=cdiv(m,L) if m>0 else 0
        for A in aps(k,L):
            U=set(K)|set(A)|{L}
            w=sorted(sum(F(1,x) for x in {i+1,L-i+1} if x not in U) for i in range(2,L//2+1))
            tot=sum(F(1,l) for l in U)+sum(w[:c])
            if best is None or tot<best: best=tot
    return best
for (k,n,case,par,lev,extra) in [(15,60,'B',None,1,()),(11,44,'B',2,2,()),(11,45,'B',2,3,(5,)),(17,69,'B',3,3,(5,6)),(10,41,'B',2,2,())]:
    if par is None:
        # buscar el escenario de nivel 1 con menor margen en (15,60)
        res=[]
        for g in range(5,n+1,2):
            if g*(k+1)<=2*n: res.append(('A',g,lvl1(k,n,K_of(k,n,'A',g))-B(k)))
        t=0
        while True:
            K=K_of(k,n,'B',t); res.append(('B',t,lvl1(k,n,K)-B(k)))
            if sum(F(1,l) for l in range(3,t+3))>B(k): break
            t+=1
        pos=[r for r in res if r[2]>0]; mn=min(pos,key=lambda r:r[2])
        print(f"(k,n)=({k},{n}) nivel1: margen minimo exacto {float(mn[2]):.7f} en {mn[:2]}; escenarios no cubiertos en nivel1: {[(r[0],r[1]) for r in res if r[2]<=0]}")
        continue
    K=K_of(k,n,case,par,extra)
    v=lvl2(k,n,K) if lev>=2 else lvl1(k,n,K)
    print(f"(k,n)=({k},{n}) {case}{par} nivel{lev} extra={extra}: cota-B_k = {float(v-B(k)):.7f} (exacto>0: {v>B(k)}) ; nivel1 = {float(lvl1(k,n,K)-B(k)):.7f}")
