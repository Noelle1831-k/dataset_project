"""Deterministic multi-key ranking of note nodes."""

from functools import cmp_to_key


def precedes(graph, left, right):
    """Order by indegree desc, weight desc, then id ascending."""
    li = graph.indeg[left]
    ri = graph.indeg[right]
    if li != ri:
        return -1 if li > ri else 1
    lw = graph.nodes[left]["weight"]
    rw = graph.nodes[right]["weight"]
    if lw != rw:
        return -1 if lw > rw else 1
    if left == right:
        return 0
    return -1 if left < right else 1


def order_nodes(graph):
    ids = graph.node_ids()
    return sorted(ids, key=cmp_to_key(lambda a, b: precedes(graph, a, b)))


def top_nodes(graph, k):
    if k <= 0:
        return ["ERR BAD_K"]
    ordered = order_nodes(graph)
    if len(ordered) == 0:
        return ["EMPTY"]
    limit = k if k < len(ordered) else len(ordered)
    lines = []
    for pos in range(limit):
        node_id = ordered[pos]
        lines.append("RANK %d %s %d %d" % (
            pos + 1, node_id, graph.indeg[node_id], graph.nodes[node_id]["weight"]))
    return lines
