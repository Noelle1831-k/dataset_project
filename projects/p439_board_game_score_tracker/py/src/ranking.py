"""Deterministic leaderboard ordering and rank lookups."""


def ranked_indices(state):
    """Sort players by total descending, then by ASCII name ascending."""
    indices = list(range(len(state.players)))
    indices.sort(key=lambda pos: (-state.players[pos].total, state.players[pos].name))
    return indices


def rank_of(state, index):
    """Return the one-based competition position of a player index."""
    order = ranked_indices(state)
    for position, candidate in enumerate(order):
        if candidate == index:
            return position + 1
    return 0


def leader_index(state):
    """Return the first ranked player, or -1 for an empty session."""
    order = ranked_indices(state)
    if not order:
        return -1
    return order[0]


def top_indices(state, limit):
    """Return at most limit leaders while preserving the full ranking order."""
    order = ranked_indices(state)
    if limit >= len(order):
        return order
    return order[:limit]
