"""Player lookup reports and filtered leaderboard rendering."""

import ranking
import store


def query_player(state, name):
    """Build the QUERY response line for a known player."""
    index = store.find_player(state, name)
    if index < 0:
        return None
    player = state.players[index]
    rank = ranking.rank_of(state, index)
    return (
        f"OK QUERY {player.name} total={player.total} plays={player.plays} "
        f"best={player.best} last={player.last} rank={rank}"
    )


def leaderboard_lines(state, limit):
    """Render the header and ordered rows for RANK."""
    order = ranking.top_indices(state, limit)
    lines = [f"OK RANK {len(order)}"]
    for position, index in enumerate(order):
        player = state.players[index]
        lines.append(
            f"{position + 1} {player.name} {player.total} {player.plays}"
        )
    return lines
