"""Predicate filtering, deterministic multi-key ordering and top-K scans."""
SORT_MODES = ("score", "kos", "hp", "id")
STATUS_MODES = ("any", "alive", "ko")


def filter_players(players, role=None, status="any", min_score=None,
                   min_hp=None, max_hp=None):
    """Apply range and categorical predicates to a detached player list."""
    selected = []
    for player in players:
        if role is not None and player.role != role:
            continue
        if status == "alive" and not player.alive():
            continue
        if status == "ko" and player.alive():
            continue
        if min_score is not None and player.score < min_score:
            continue
        if min_hp is not None and player.hp < min_hp:
            continue
        if max_hp is not None and player.hp > max_hp:
            continue
        selected.append(player)
    return selected


def sort_players(players, mode="score"):
    """Sort by a primary statistic and stable domain-specific tie-breakers."""
    if mode == "kos":
        key = lambda p: (-p.kos, -p.score, -p.wins, p.pid)
    elif mode == "hp":
        key = lambda p: (-p.hp, -p.max_hp, -p.score, p.pid)
    elif mode == "id":
        key = lambda p: (p.pid,)
    else:
        key = lambda p: (-p.score, -p.kos, -p.wins, p.pid)
    return sorted(players, key=key)


def top_k(players, limit, mode="score"):
    """Select at most `limit` entries after a full deterministic ordering."""
    ordered = sort_players(players, mode)
    if limit is None or limit > len(ordered):
        return ordered
    return ordered[:limit]


def leaderboard(players, limit):
    """Rank all contestants by score, knockouts, wins and id."""
    return top_k(players, limit, "score")
