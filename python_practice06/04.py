n = int(input())
a = list(map(int, input().split()))

path = [1]
cur = 1
while a[cur - 1] != 0:
    cur = a[cur - 1]
    path.append(cur)

result = path + path[-2::-1]
print(*result)
