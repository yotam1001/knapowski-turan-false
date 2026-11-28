"""Independent cross-check of race4.c (illustration only): numpy sieve, then the same counts.
Usage: python race/check_numpy.py 100000000  (needs about 2 GB of RAM at 10^8)"""
import sys
import numpy as np

N = int(sys.argv[1]) if len(sys.argv) > 1 else 10**8
s = np.ones(N + 1, dtype=bool); s[:2] = False; s[4::2] = False
for p in range(3, int(N**0.5) + 1, 2):
    if s[p]:
        s[p*p::2*p] = False
x = np.arange(N + 1)
step = np.where(s & (x % 4 == 3), 1, 0) - np.where(s & (x % 4 == 1), 1, 0)
d = np.cumsum(step)[1:]          # d[x-1] = pi(x;4,3) - pi(x;4,1), x = 1..N
X = 10
while X <= N:
    dd = d[:X]
    print(f"X={X} pos={(dd>0).sum()} zero={(dd==0).sum()} neg={(dd<0).sum()}")
    X *= 10
neg = d < 0
starts = np.flatnonzero(neg[1:] & ~neg[:-1]) + 2   # x where d becomes negative
print("first negative x of each run (first 5):", starts[:5].tolist(), "runs:", len(starts) + int(neg[0]))
