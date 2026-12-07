"""Deterministic ranking of learned skills."""


def sort_key(node):
    """Power first, then cheaper cost, then the stable numeric ID."""
    return (-node["power"], node["cost"], node["id"])


def rank_by_power(nodes):
    ranked = list(nodes)
    ranked.sort(key=sort_key)
    return ranked


def rank_learned(state, limit):
    learned = []
    for node in state["nodes"].values():
        if node["learned"]:
            learned.append(node)
    ranked = rank_by_power(learned)
    if limit < len(ranked):
        return ranked[:limit]
    return ranked


def strongest_two(state):
    ranked = rank_learned(state, 2)
    if len(ranked) < 2:
        return 0
    total = 0
    for node in ranked:
        total += node["power"]
    return total
