n = int(input())
heights = list(map(int, input().split()))

for i, h in enumerate(heights, 1):
    if h >= 270:
        print("Crash", i)
        break
else:
    print("No crash")
