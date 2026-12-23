import sys

data = sys.stdin.read().split()
n = int(data[0])
a = list(map(int, data[1:n + 1]))

res = []
mx = None
cnt = 0
for x in a:
    if mx is None or x > mx:
        mx = x
        cnt = 1
    elif x == mx:
        cnt += 1
    res.append(f"{mx} {cnt}")

print("\n".join(res))
