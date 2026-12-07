"""Predicate filtering, deterministic multi-key ordering and top-K selection."""

from domain import score_player


def apply_filters(players, target, role=None, min_score=0):
    """Return players passing the optional role and score predicates."""
    selected = []
    for player in players:
        score = score_player(player, target)
        if role is not None and player.role != role:
            continue
        if score < min_score:
            continue
        selected.append((player, score))
    return selected


def rank_players(players, target, role=None, min_score=0):
    """Filter then sort by score, goal, resources and identifier."""
    selected = apply_filters(players, target, role, min_score)
    selected.sort(key=lambda pair: (-pair[1], -pair[0].goal, -pair[0].res, pair[0].ident))
    return selected


def top_k(players, target, limit, role=None, min_score=0):
    """Resolve the filtered ranking and its requested prefix."""
    ranked = rank_players(players, target, role, min_score)
    return ranked[:limit], len(ranked)
