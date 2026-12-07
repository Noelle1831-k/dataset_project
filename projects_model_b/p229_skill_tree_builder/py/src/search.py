"""Filtering, ordered scanning, and top-K leaderboard selection."""

from domain import score_of


def filter_nodes(engine, tier, state_filter):
    """Return tier/id ordered nodes matching an optional tier and status."""
    selected = []
    for node in engine.registry.all_nodes():
        if tier is not None and node.tier != tier:
            continue
        current = engine.node_status(node)
        if state_filter != "all" and current != state_filter:
            continue
        selected.append(node)
    return selected


def top_nodes(engine, limit):
    """Rank allocated nodes with explicit multi-key tie-breaking."""
    ranked = [node for node in engine.registry.nodes.values() if node.ranks > 0]
    ranked.sort(key=lambda n: (-score_of(n), -n.ranks, -n.tier, n.skill_id))
    if limit < len(ranked):
        return ranked[:limit]
    return ranked


def total_score(engine):
    """Sum the integer score of every allocated node."""
    total = 0
    for node in engine.registry.nodes.values():
        if node.ranks > 0:
            total += score_of(node)
    return total
