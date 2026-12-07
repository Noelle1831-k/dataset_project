"""Deterministic candidate-swap search and multi-key top-K ranking."""

from mutations import collect_matches


def immediate_gain(game, r1, c1, r2, c2):
    """Evaluate one adjacent swap, always restoring the original board."""
    board = game["board"]
    board[r1][c1], board[r2][c2] = board[r2][c2], board[r1][c1]
    blocks = len(collect_matches(game))
    board[r1][c1], board[r2][c2] = board[r2][c2], board[r1][c1]
    if blocks == 0:
        return 0
    return blocks * 10


def candidate_swaps(game):
    """Collect every right/down swap that creates an immediate match."""
    candidates = []
    n = game["n"]
    for row in range(n):
        for col in range(n):
            if col + 1 < n:
                gain = immediate_gain(game, row, col, row, col + 1)
                if gain > 0:
                    candidates.append((gain, row, col, row, col + 1))
            if row + 1 < n:
                gain = immediate_gain(game, row, col, row + 1, col)
                if gain > 0:
                    candidates.append((gain, row, col, row + 1, col))
    return candidates


def best_moves(game, limit):
    """Sort by descending gain, then all four coordinates ascending."""
    candidates = candidate_swaps(game)
    candidates.sort(key=lambda item: (-item[0], item[1], item[2], item[3], item[4]))
    selected = candidates[:limit]
    lines = ["BEST " + str(len(selected))]
    for gain, r1, c1, r2, c2 in selected:
        lines.append(
            "B {} {} {} {} {}".format(r1, c1, r2, c2, gain)
        )
    return lines
