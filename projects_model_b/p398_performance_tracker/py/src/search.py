"""Deterministic predicate filtering and ranked leaderboard selection."""


def order_players(players, metric):
    """Sort by score descending then exact name ascending."""
    return sorted(players, key=lambda player: (-player.metrics[metric], player.name))


def filter_players(registry, metric, minimum, sport, limit):
    """Return a limited ranked slice plus the full match count."""
    matches = [
        player for player in registry.all_players()
        if player.metrics[metric] >= minimum
        and (sport == "*" or player.sport == sport)
    ]
    ordered = order_players(matches, metric)
    return ordered[:limit], len(ordered)


def leaderboard(registry, metric, top):
    """Select the best athletes for one metric."""
    ordered = order_players(registry.all_players(), metric)
    return ordered[:top], len(ordered)


def entry_text(players, metric):
    """Render a canonical comma-separated score list."""
    if not players:
        return "-"
    return ",".join(f"{player.name}:{player.metrics[metric]}" for player in players)
