"""Group the NEGRUN lines printed by race4 into the regions listed in data/regions_1e10.tsv.

A negative run is a maximal interval of integers x with d(x) = pi(x;4,3) - pi(x;4,1) < 0.
Consecutive runs belong to the same region unless the next run starts more than 1% beyond the
end of the previous one (start > 1.01 * previous end).

Usage: python regions.py data/race4_1e10.txt > data/regions_1e10.tsv
"""
import sys

runs = []
with open(sys.argv[1]) as f:
    for line in f:
        if line.startswith("NEGRUN ") and "open at N" not in line:
            parts = line.split()
            start, end, mind = int(parts[2]), int(parts[3]), int(parts[4].split("=")[1])
            runs.append((start, end, mind))

regions = []
for start, end, mind in runs:
    if regions and start <= 1.01 * regions[-1][1]:
        r = regions[-1]
        regions[-1] = [r[0], end, min(r[2], mind), r[3] + 1, r[4] + end - start + 1]
    else:
        regions.append([start, end, mind, 1, end - start + 1])

print("first_x_with_d_neg\tlast_x_with_d_neg\tmin_d\tnegative_runs\tintegers_with_d_neg")
for r in regions:
    print("\t".join(map(str, r)))
