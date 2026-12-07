"""Aggregate metrics, longest chain depth and integer-only report formatting."""

from query import nodes_on_cycle


def degree_table(store):
    result = {}
    for nid in store.all_ids():
        result[nid] = [0, 0]
    for src, dst in store.edges:
        if src in result:
            result[src][0] += 1
        if dst in result:
            result[dst][1] += 1
    return result


def longest_path(store):
    ids = store.all_ids()
    if not ids:
        return 0
    bound = len(ids)
    best = {}
    for nid in ids:
        best[nid] = 1
    rounds = 0
    while rounds < bound:
        changed = False
        for src, dst in store.edges:
            if best[dst] + 1 <= bound and best[src] < best[dst] + 1:
                best[src] = best[dst] + 1
                changed = True
        if not changed:
            break
        rounds += 1
    maximum = 0
    for nid in ids:
        if best[nid] > maximum:
            maximum = best[nid]
    return maximum


def orphan_count(store):
    table = degree_table(store)
    total = 0
    for nid in table:
        if table[nid][0] == 0 and table[nid][1] == 0:
            total += 1
    return total


def average_fanout_bp(store):
    nodes = store.node_count()
    if nodes == 0:
        return 0
    return (store.edge_count() * 10000) // nodes


def stats_line(store):
    nodes = store.node_count()
    edges = store.edge_count()
    orphans = orphan_count(store)
    depth = longest_path(store)
    avgfan = average_fanout_bp(store)
    cyclic = nodes_on_cycle(store)
    return "OK STATS nodes=%d edges=%d orphans=%d maxdepth=%d avgfan_bp=%d cyclic=%d" % (
        nodes, edges, orphans, depth, avgfan, cyclic)


def impact_line(nid, dependents):
    parts = ["OK", "IMPACT", str(nid), str(len(dependents))]
    for other in dependents:
        parts.append(str(other))
    return " ".join(parts)


def cycle_line(cycle):
    if cycle is None:
        return "OK CYCLE NONE"
    parts = ["OK", "CYCLE", str(len(cycle))]
    for nid in cycle:
        parts.append(str(nid))
    return " ".join(parts)


def rank_line(k, pairs):
    parts = ["OK", "RANK", str(k), str(len(pairs))]
    for nid, score in pairs:
        parts.append("%d:%d" % (nid, score))
    return " ".join(parts)
