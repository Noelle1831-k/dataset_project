"""Weighted shortest-path search with deterministic multi-key tie-breaking."""

INF = 1 << 60


def chain(best, node):
    """Reconstruct the id sequence from the source down to node."""
    ids = []
    cur = node
    while cur is not None:
        ids.append(cur)
        cur = best[cur]["prev"]
    ids.reverse()
    return ids


def key_better(best, left, right):
    """True when left outranks right by cost, then hops, then id sequence."""
    a = best[left]
    b = best[right]
    if a["cost"] != b["cost"]:
        return a["cost"] < b["cost"]
    if a["hops"] != b["hops"]:
        return a["hops"] < b["hops"]
    ka = chain(best, left)
    kb = chain(best, right)
    return ka < kb


def shortest_path(graph, src, dst):
    """Dijkstra over (cost, hops, path) returning (hops, cost, ids) or None."""
    best = {}
    for node_id in graph.node_ids():
        best[node_id] = {"cost": INF, "hops": 0, "prev": None}
    best[src]["cost"] = 0
    visited = set()
    while True:
        pick = None
        for node_id in graph.node_ids():
            if node_id in visited or best[node_id]["cost"] >= INF:
                continue
            if pick is None or key_better(best, node_id, pick):
                pick = node_id
        if pick is None:
            break
        visited.add(pick)
        if pick == dst:
            break
        base = best[pick]
        for nxt in graph.out[pick]:
            if nxt in visited:
                continue
            cand_cost = base["cost"] + graph.edges[(pick, nxt)]["weight"]
            cand_hops = base["hops"] + 1
            cur = best[nxt]
            improve = False
            if cand_cost < cur["cost"]:
                improve = True
            elif cand_cost == cur["cost"] and cand_hops < cur["hops"]:
                improve = True
            elif cand_cost == cur["cost"] and cand_hops == cur["hops"]:
                old = chain(best, nxt)
                new = chain(best, pick) + [nxt]
                if new < old:
                    improve = True
            if improve:
                cur["cost"] = cand_cost
                cur["hops"] = cand_hops
                cur["prev"] = pick
    result = best[dst]
    if result["cost"] >= INF:
        return None
    return (result["hops"], result["cost"], chain(best, dst))


def format_path(graph, src, dst):
    if not graph.has_node(src) or not graph.has_node(dst):
        return ["ERR NO_NODE"]
    if src == dst:
        return ["PATH 0 0 " + src]
    found = shortest_path(graph, src, dst)
    if found is None:
        return ["ERR NO_PATH"]
    hops, cost, ids = found
    return ["PATH %d %d %s" % (hops, cost, " ".join(ids))]
