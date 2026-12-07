"""Predicate lookups, board scans and deterministic leaderboard sorting."""


def ranking(registry):
    """Sort players by score, then placement count, then ascending id."""
    states = list(registry.players.values())
    return sorted(states, key=lambda state: (-state.score, -state.placements, state.pid))


def find_player(registry, pid):
    """Return a requested player or None when the id is absent."""
    return registry.player(pid)


def occupied_cells(registry):
    """Scan occupied coordinates in deterministic row-major order."""
    seen = []
    for row in range(registry.rows):
        for col in range(registry.cols):
            placement = registry.cell(row, col)
            if placement is not None:
                seen.append(placement)
    return seen


def cells_for_player(registry, pid):
    """Filter the board to placements owned by one player."""
    return [item for item in occupied_cells(registry) if item.player == pid]


def render_cell(placement):
    """Render a compact canonical cell record."""
    if placement is None:
        return None
    return (
        f"CELL row={placement.row} col={placement.col} tile={placement.tile} "
        f"player={placement.player} points={placement.points}"
    )


def top_player(registry):
    """Return the first leaderboard entry, or None for an empty table."""
    board = ranking(registry)
    return board[0] if board else None


def leaderboard_lines(registry):
    """Build all ranked output lines for the LEADERBOARD command."""
    lines = [f"LEADERBOARD players={len(registry.players)}"]
    for position, state in enumerate(ranking(registry), start=1):
        lines.append(
            f"RANK {position} player={state.pid} score={state.score} "
            f"placements={state.placements} best={state.best}"
        )
    return lines
