"""Candidate scanning, deterministic hint ranking and top-cell selection."""

from domain import EMPTY, SIZE, in_bounds


def candidate_count(registry, row, col):
    """Return the number of legal symbols for a coordinate."""
    return len(registry.candidate_values(row, col))


def total_candidates(registry):
    """Sum legal candidates over every empty cell."""
    total = 0
    for row in range(1, SIZE + 1):
        for col in range(1, SIZE + 1):
            if not registry.occupied(row, col):
                total += candidate_count(registry, row, col)
    return total


def empty_coordinates(registry):
    """Enumerate empty cells in row-major order."""
    found = []
    for row in range(1, SIZE + 1):
        for col in range(1, SIZE + 1):
            if registry.value_at(row, col) == EMPTY:
                found.append((row, col))
    return found


def best_hint(registry):
    """Select minimum-candidate empty cell, then row-major smallest glyph."""
    best = None
    for row, col in empty_coordinates(registry):
        values = registry.candidate_values(row, col)
        if not values:
            continue
        key = (len(values), row, col)
        if best is None or key < best[0]:
            best = (key, row, col, values[0], len(values))
    if best is None:
        return None
    return best[1], best[2], best[3], best[4]


def rank_empty_cells(registry):
    """Return all hintable cells sorted by candidate pressure and position."""
    ranked = []
    for row, col in empty_coordinates(registry):
        values = registry.candidate_values(row, col)
        if values:
            ranked.append((len(values), row, col, values[0]))
    ranked.sort()
    return ranked
