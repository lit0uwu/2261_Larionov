import sys

s = ''.join(sys.stdin.read().split())
s = s.ljust(64, '.')
board = [s[i * 8:(i + 1) * 8] for i in range(8)]

def count(color, d, start, enemy):
    total = 0
    for i in range(8):
        for j in range(8):
            if board[i][j] != color:
                continue
            ni = i + d
            if not 0 <= ni < 8:
                continue
            if board[ni][j] == '.':
                total += 1
                n2 = i + 2 * d
                if i == start and 0 <= n2 < 8 and board[n2][j] == '.':
                    total += 1
            for dj in (-1, 1):
                nj = j + dj
                if 0 <= nj < 8 and board[ni][nj] == enemy:
                    total += 1
    return total

print(count('w', -1, 6, 'b'), count('b', 1, 1, 'w'))
