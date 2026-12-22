# Comprobacion de las constantes de la seccion k>=300 (paper.tex, Sec. 7), con mpmath si existe, si no con fracciones/float.
from fractions import Fraction as F
import math
def H(m): return sum(F(1,i) for i in range(1,m+1))
k=300
f4=lambda k: F(k,2)-F(5,8)-F(3,8*(4*k+1))
# f(4k+1) exacto
n=4*k+1; fe=F(6*k*(n-k),n)-n
print("f(4k+1) exacto == formula:", fe==f4(k), float(fe))
# ceil(f-2t) >= (k-1)/2-2t para k par e impar (comprobacion directa k=300..2000)
bad=[kk for kk in range(300,3001) if math.ceil(min(F(6*kk*(nn-kk),nn)-nn for nn in (2*kk,4*kk+1))) < F(kk-1,2)]
print("ceil(min f) >= (k-1)/2 falla en:", bad[:5])
# concavidad: minimo de f en [2k,4k+1] se alcanza en extremos -> comprobar directamente para algunos k
for kk in (300,301,555,1000):
    m=min(F(6*kk*(nn-kk),nn)-nn for nn in range(2*kk,4*kk+2))
    print(kk, "min f sobre enteros =", float(m), " f(4k+1)=", float(f4(kk)), m==f4(kk))
L=math.log
vals={
 "h2 par: 1/2 ln((2k+1)/(k+1)) > 0.345": 0.5*L((2*k+1)/(k+1)),
 "h2 par: suma exacta sum_{j=k+1}^{2k} 1/(2j)": float(sum(F(1,2*j) for j in range(k+1,2*k+1))),
 "h2 impar: 1/2 ln((4k+3)/(2k+3)) > 0.345": 0.5*L((4*k+3)/(2*k+3)),
 "h2 impar: suma exacta sum_{j=k+1}^{2k} 1/(2j+1)": float(sum(F(1,2*j+1) for j in range(k+1,2*k+1))),
 "h2 impar a<=maxS: 1/2 ln((2k+3)/(k/8+4)) > 1": 0.5*L((2*k+3)/(k/8+4)),
 "h1 a>=k+4: ln((4k+2)/(3k+2)) > 0.2871": L((4*k+2)/(3*k+2)),
 "h1 a>=k+4: suma exacta 3k+2..4k+1": float(sum(F(1,l) for l in range(3*k+2,4*k+2))),
 "h1 maxS<a<=k+3: 1/2 ln((2k+3)/(k+4)) > 0.342": 0.5*L((2*k+3)/(k+4)),
 "h1 a<=maxS caso B: 1/2 ln((k+3)/(k/8+4)) > 0.99": 0.5*L((k+3)/(k/8+4)),
 "h1 a<=maxS caso A: 1/2 ln((k+3)/9) > 1.7": 0.5*L((k+3)/9),
 "A: 1/2 ln(2k/(k-1)) <= 0.3483": 0.5*L(2*k/(k-1)),
 "B t=1,2: 1/2 ln(2k/(k-9)) <= 0.362": 0.5*L(2*k/(k-9)),
 "B 3<=t<=k/8: 1/2 ln(4k/(k-2)) <= 0.6965": 0.5*L(4*k/(k-2)),
 "1/7+0.28": 1/7+0.28, "1/3+0.28": 1/3+0.28, "1/3+1/5+0.28": 1/3+1/5+0.28,
}
for a,b in vals.items(): print(f"{b:.6f}  {a}")
g=0.5772156649015329
for kk in (266,267,300):
    print(kk, "1/2 ln k - 2.7909 - 1/(4k) =", 0.5*L(kk)-2.7909-1/(4*kk), " cte exacta ln8 - g/2 + 1 =", L(8)-g/2+1)
# comprobacion directa del caso t>k/8: H_{t+2}-3/2 > B_k para t+2 > k/8, k=300..3000
badt=[]
for kk in range(300,3001):
    t=kk//8+1  # menor t entero con t>k/8
    if not (H(t+2)-F(3,2) > (H(kk)-1)/2): badt.append(kk)
    if kk>400: break
print("caso t>k/8 directo falla en:", badt)
