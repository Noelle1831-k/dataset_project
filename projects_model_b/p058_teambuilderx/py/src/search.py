"""Roster predicates and deterministic leaderboard ordering."""


def player_matches(player, sport=None, min_rating=None):
    """Evaluate the report predicate for one athlete."""
    if sport is not None and player.sport != sport:
        return False
    if min_rating is not None and player.rating < min_rating:
        return False
    return True


def filter_sport(players, sport):
    """Return athletes belonging to one sport in their incoming order."""
    return [player for player in players if player_matches(player, sport=sport)]


def rank_top(players, limit):
    """Sort by rating descending, sessions descending, then id ascending."""
    ordered = sorted(
        players,
        key=lambda player: (-player.rating, -player.sessions, player.ident),
    )
    if limit <= 0:
        return []
    return ordered[:limit]


def top_ids(players, limit):
    """Return only the stable leaderboard ids for reporting."""
    return [player.ident for player in rank_top(players, limit)]
