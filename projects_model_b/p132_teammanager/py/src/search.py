"""Predicate filtering, deterministic ordering and top-K selection."""


def filter_players(players, role=None, min_rating=None):
    """Return players matching the optional role and rating floor."""
    selected = []
    for player in players:
        if role is not None and player.role != role:
            continue
        if min_rating is not None and player.rating < min_rating:
            continue
        selected.append(player)
    return selected


def sort_players(players, field, order):
    """Sort by the requested field, keeping player ID ascending on ties."""
    if field == "id":
        return sorted(players, key=lambda player: player.player_id,
                      reverse=(order == "desc"))
    ordered = sorted(players, key=lambda player: player.player_id)
    return sorted(ordered, key=lambda player: getattr(player, field),
                  reverse=(order == "desc"))


def top_players(players, limit):
    """Return the leaderboard: rating desc, form desc, ID asc."""
    ordered = sorted(players, key=lambda player: player.player_id)
    ranked = sorted(ordered, key=lambda player: (-player.rating, -player.form))
    return ranked[:limit]
