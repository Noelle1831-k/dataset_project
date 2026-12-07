"""Deterministic MRV ranking, backtracking solver and hint selection."""

from store import CELLS
from query import candidate_values


def ranked_empties(cells):
    """Rank empty cells by (candidate count, flat row-major index)."""
    entries = []
    for idx in range(CELLS):
        if cells[idx] == 0:
            values = candidate_values(cells, idx)
            entries.append((len(values), idx, values))
    entries.sort(key=lambda entry: (entry[0], entry[1]))
    return entries


def _dfs(grid):
    """Mutate grid into the next lexicographically deterministic solution."""
    entries = ranked_empties(grid)
    if not entries:
        return True
    _count, idx, values = entries[0]
    if not values:
        return False
    for symbol in values:
        grid[idx] = symbol
        if _dfs(grid):
            return True
        grid[idx] = 0
    return False


def solve_cells(cells):
    """Return a solved copy, or None when the current placements are impossible."""
    grid = list(cells)
    if _dfs(grid):
        return grid
    return None


def best_hint(board):
    """Return (row, col, symbol) for the highest-priority empty cell."""
    if not board.ready:
        return None
    solved = solve_cells(board.cells)
    if solved is None:
        return None
    entries = ranked_empties(board.cells)
    if not entries:
        return None
    idx = entries[0][1]
    return idx // 9 + 1, idx % 9 + 1, solved[idx]
