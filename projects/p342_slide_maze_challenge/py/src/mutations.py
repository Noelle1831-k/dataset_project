"""Move application and puzzle state transitions."""

import history


def apply_move(level, direction, steps):
    history.push_history(level)
    level.moves += 1
    dx = 0
    dy = 0
    if direction == "U":
        dy = -1
    elif direction == "D":
        dy = 1
    elif direction == "L":
        dx = -1
    else:
        dx = 1
    for _ in range(steps):
        nx = level.px + dx
        ny = level.py + dy
        if nx < 0 or ny < 0 or nx >= level.cols or ny >= level.rows:
            break
        if level.grid[ny][nx] == "#":
            break
        cell = level.grid[ny][nx]
        level.grid[level.py][level.px] = "."
        level.px = nx
        level.py = ny
        if cell == "*":
            level.stars += 1
            level.score += 10
        elif cell == "T":
            level.traps += 1
            level.score -= 5
        elif cell == "E":
            level.status = "SOLVED"
            level.score += 20
        level.grid[ny][nx] = "P"
        if cell == "T" or cell == "E":
            break
    return level
