"""Bounded undo snapshots and inverse state replay."""

LIMIT = 100


def capture(level):
    return (
        [row[:] for row in level.grid],
        level.px,
        level.py,
        level.status,
        level.moves,
        level.score,
        level.stars,
        level.traps,
    )


def push_history(level):
    if len(level.history) >= LIMIT:
        level.history.pop(0)
    level.history.append(capture(level))


def undo(level):
    if not level.history:
        return False
    grid, px, py, status, moves, score, stars, traps = level.history.pop()
    level.grid = [row[:] for row in grid]
    level.px = px
    level.py = py
    level.status = status
    level.moves = moves
    level.score = score
    level.stars = stars
    level.traps = traps
    return True
