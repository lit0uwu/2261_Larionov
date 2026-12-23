n = int(input())
names = [input().strip() for _ in range(n)]
res = [str(i + 1) for i in range(1, n - 1) if names[i - 1] == names[i + 1]]
print(" ".join(res) if res else -1)
