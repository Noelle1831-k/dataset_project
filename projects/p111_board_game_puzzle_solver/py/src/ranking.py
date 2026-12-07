"""Deterministic press-pattern search via the exact row-chase method."""

DR = (0, -1, 1, 0, 0)
DC = (0, 0, 0, -1, 1)


def apply_press(grid, rows, cols, r, c):
    for k in range(5):
        nr = r + DR[k]
        nc = c + DC[k]
        if 0 <= nr < rows and 0 <= nc < cols:
            grid[nr][nc] = 1 - grid[nr][nc]


def chase(grid, rows, cols, mask):
    """Press row 0 by mask, then chase each lit cell into the next row."""
    presses = []
    work = []
    for r in range(rows):
        work.append(list(grid[r]))
    for c in range(cols):
        if (mask >> c) & 1:
            apply_press(work, rows, cols, 0, c)
            presses.append((0, c))
    for r in range(rows - 1):
        for c in range(cols):
            if work[r][c] == 1:
                apply_press(work, rows, cols, r + 1, c)
                presses.append((r + 1, c))
    for c in range(cols):
        if work[rows - 1][c] == 1:
            return None
    return presses


def better(candidate, best):
    """Fewer presses wins; ties use the lexicographically smallest list."""
    if best is None:
        return True
    if len(candidate) != len(best):
        return len(candidate) < len(best)
    for i in range(len(candidate)):
        if candidate[i][0] != best[i][0]:
            return candidate[i][0] < best[i][0]
        if candidate[i][1] != best[i][1]:
            return candidate[i][1] < best[i][1]
    return False


def solve_board(board):
    best = None
    limit = 1 << board.cols
    mask = 0
    while mask < limit:
        candidate = chase(board.cells, board.rows, board.cols, mask)
        if candidate is not None and better(candidate, best):
            best = candidate
        mask += 1
    return best


def solve_report(board):
    presses = solve_board(board)
    if presses is None:
        return ["SOLVE NONE"]
    lines = ["SOLVE %d" % len(presses)]
    for (r, c) in presses:
        lines.append("PRESS %d %d" % (r, c))
    return lines
