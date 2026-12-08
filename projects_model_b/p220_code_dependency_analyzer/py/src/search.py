"""Predicate filtering, range scans and top-K leaderboard ranking."""
from domain import ERR_EMPTY, ERR_NOENT


def sort_key(node):
    """Ranking key: fan-in desc, loc desc, name asc."""
    return (-len(node.in_edges), -node.loc, node.name)


def rank_nodes(registry, k):
    """Return the top-k modules under the canonical ranking key."""
    names = registry.sorted_names()
    nodes = [registry.get(n) for n in names]
    nodes.sort(key=sort_key)
    return nodes[:k]


def impact_set(registry, name):
    """Reverse-reachable dependents of a module, excluding itself."""
    seen = set()
    queue = [name]
    head = 0
    while head < len(queue):
        cur = queue[head]
        head += 1
        node = registry.get(cur)
        if node is None:
            continue
        for src in sorted(node.in_edges):
            if src == name:
                continue
            if src not in seen:
                seen.add(src)
                queue.append(src)
    return sorted(seen)


def scan_by_loc(registry, lo, hi):
    """Range scan over line counts, inclusive on both bounds."""
    hits = []
    for name in registry.sorted_names():
        node = registry.get(name)
        if node is None:
            continue
        if lo <= node.loc <= hi:
            hits.append(name)
    return hits


def filter_degree(registry, min_degree):
    """Filter modules whose total degree meets a floor."""
    hits = []
    for name in registry.sorted_names():
        node = registry.get(name)
        if node is None:
            continue
        if node.degree_total() < min_degree:
            continue
        hits.append(name)
    return hits


def leaderboard_lines(registry, k):
    """Render the top-k table, or an error tuple when the graph is empty."""
    if registry.is_empty():
        return ("ERR", ERR_EMPTY, "LEADERBOARD", str(k))
    rows = rank_nodes(registry, k)
    lines = ["LEADERBOARD %d" % k]
    rank = 1
    for node in rows:
        lines.append("%d %s in=%d out=%d loc=%d" % (
            rank, node.name, len(node.in_edges), len(node.out_edges), node.loc))
        rank += 1
    return ("OK", lines)


def impact_lines(registry, name):
    """Render the impact report for one module."""
    node = registry.get(name)
    if node is None:
        return ("ERR", ERR_NOENT, "IMPACT", name)
    deps = impact_set(registry, name)
    return ("OK", [
        "IMPACT %s dependents=%d direct=%d fanout=%d" % (
            name, len(deps), len(node.in_edges), len(node.out_edges)),
        "DEPENDENTS " + (",".join(deps) if deps else "-"),
    ])
