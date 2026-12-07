"""Predicate filtering, multi-key ordering and graph route search."""

from domain import render_segment
from lexer import dec_enum, dec_int

SORT_FIELDS = ("ID", "QUALITY", "FLOW", "LENGTH", "TIME")


def matches(seg, cls, min_quality, max_flow):
    """Conjunction of the optional FILTER predicates."""
    if cls is not None and seg.cls != cls:
        return False
    if min_quality is not None and seg.quality < min_quality:
        return False
    if max_flow is not None and seg.flow > max_flow:
        return False
    return True


def sort_key(seg, field):
    """Ascending total order: primary value first, identifier as tie-break."""
    if field == "QUALITY":
        return (seg.quality, seg.sid)
    if field == "FLOW":
        return (seg.flow, seg.sid)
    if field == "LENGTH":
        return (seg.length, seg.sid)
    if field == "TIME":
        return (seg.travel_time(), seg.sid)
    return (seg.sid,)


def apply_filter(repo, pairs):
    """Return (matched_total, emitted_rows) for one FILTER command."""
    cls = dec_enum(pairs, "class", ("HWY", "ART", "LOC"), default=None)
    min_quality = dec_int(pairs, "min_quality", 0, 100, default=None)
    max_flow = dec_int(pairs, "max_flow", 0, 1000, default=None)
    field = dec_enum(pairs, "sort", SORT_FIELDS, default="ID")
    order = dec_enum(pairs, "order", ("ASC", "DESC"), default="ASC")
    limit = dec_int(pairs, "limit", 0, 100, default=100)
    rows = [seg for seg in repo.ordered() if matches(seg, cls, min_quality, max_flow)]
    rows.sort(key=lambda seg: sort_key(seg, field))
    if order == "DESC":
        rows.reverse()
    return len(rows), rows[:limit]


def find_route(repo, src, dst, pref):
    """Deterministic Dijkstra ordered by (cost, hops, node name)."""
    if src == dst:
        return 0, 0, [src]
    adj = {}
    for seg in repo.ordered():
        adj.setdefault(seg.a, []).append(seg)
        adj.setdefault(seg.b, []).append(seg)
    if src not in adj or dst not in adj:
        return None
    nodes = sorted(adj.keys())
    dist = dict((node, None) for node in nodes)
    hops = dict((node, 0) for node in nodes)
    prev = {}
    dist[src] = 0
    settled = set()
    while True:
        best = None
        for node in nodes:
            if node in settled or dist[node] is None:
                continue
            cand = (dist[node], hops[node], node)
            if best is None or cand < best:
                best = cand
        if best is None:
            break
        cur = best[2]
        settled.add(cur)
        if cur == dst:
            break
        for seg in adj[cur]:
            other = seg.b if seg.a == cur else seg.a
            if other in settled:
                continue
            cand_dist = dist[cur] + seg.weight(pref)
            cand_hops = hops[cur] + 1
            if dist[other] is None or cand_dist < dist[other] or (
                    cand_dist == dist[other] and cand_hops < hops[other]):
                dist[other] = cand_dist
                hops[other] = cand_hops
                prev[other] = (cur, seg)
    if dist[dst] is None:
        return None
    path = [dst]
    while path[-1] != src:
        path.append(prev[path[-1]][0])
    path.reverse()
    return dist[dst], hops[dst], path


def render_rows(rows):
    """Materialise FILTER rows into canonical SEG lines."""
    return [render_segment(seg) for seg in rows]
