"""Predicate scans, multi-key ordering and top-K selection."""

from domain import BLOCK, EMPTY, EXIT_TILE, PLAYER, WALL, in_bounds


def filter_blocks(registry, predicate):
    """Return block triples (id, row, col) accepted by a predicate."""
    accepted = []
    for block_id in registry.all_ids():
        row, col = registry.position(block_id)
        if predicate(row, col):
            accepted.append((block_id, row, col))
    return accepted


def cell_type(board, registry, row, col):
    """Classify a board cell for the QUERY cell subcommand."""
    if not in_bounds(board, row, col):
        return WALL
    if (row, col) == board.player:
        return PLAYER
    if registry.at(row, col) is not None:
        return BLOCK
    if (row, col) == board.exit:
        return EXIT_TILE
    return EMPTY


def sorted_blocks(registry):
    """All blocks in canonical row/column/id order."""
    values = filter_blocks(registry, lambda row, col: True)
    values.sort(key=lambda item: (item[1], item[2], item[0]))
    return values


def near_blocks(registry, row, col, radius, limit):
    """Find blocks inside a Manhattan radius, nearest first."""
    found = filter_blocks(
        registry,
        lambda r, c: abs(r - row) + abs(c - col) <= radius,
    )
    ranked = []
    for block_id, r, c in found:
        ranked.append((abs(r - row) + abs(c - col), block_id, r, c))
    ranked.sort(key=lambda item: (item[0], item[1]))
    return ranked[:limit]


def top_blocks(registry, key, limit):
    """Top-K projection ordered by row or column, then id."""
    values = filter_blocks(registry, lambda row, col: True)
    if key == "col":
        values.sort(key=lambda item: (item[2], item[1], item[0]))
    else:
        values.sort(key=lambda item: (item[1], item[2], item[0]))
    return values[:limit]
