"""Predicate reports, forecasts, and deterministic shortest-path routing."""

import domain
import lexer
import metrics
from lexer import ProtocolError


def forecast(repository, pairs):
    """Render a single segment forecast at an integer horizon."""
    lexer.reject_extra(pairs, {"id", "horizon"})
    sid = lexer.parse_id(pairs, "id")
    horizon = lexer.parse_int(pairs, "horizon", 1, 24, False, 1)
    segment = repository.get(sid)
    volume = domain.demand_volume(segment, horizon)
    score = domain.congestion_bps(segment, horizon)
    delay = domain.delay_sec(segment, horizon)
    return ["PREDICT id=%s horizon=%d volume=%d base_sec=%d pressure_bps=%d "
            "congestion_bps=%d delay_sec=%d level=%s"
            % (segment.sid, horizon, volume, domain.base_time_sec(segment),
               min(10000, (volume * 10000) // segment.capacity_vph),
               score, delay, domain.level_name(score))]


def _adjacency(repository, horizon):
    """Build sorted directed adjacency lists of open segments."""
    graph = {}
    for segment in repository.values():
        if segment.status == domain.STATUS_CLOSED:
            continue
        graph.setdefault(segment.origin, []).append(segment)
    for origin in graph:
        graph[origin].sort(key=lambda item: (item.dest, item.sid))
    return graph


def _pick_node(distances, hops, visited):
    """Select the lexicographically smallest best unvisited node."""
    best = None
    for node in distances:
        if node in visited:
            continue
        key = (distances[node], hops[node], node)
        if best is None or key < best:
            best = key
    return None if best is None else best[2]


def route(repository, pairs):
    """Run Dijkstra over predicted delays with stable hop/node tie-breaks."""
    lexer.reject_extra(pairs, {"from", "to", "horizon"})
    origin = lexer.parse_id(pairs, "from")
    dest = lexer.parse_id(pairs, "to")
    horizon = lexer.parse_int(pairs, "horizon", 1, 24, False, 1)
    if origin == dest:
        return ["ROUTE from=%s to=%s segments=0 time_sec=0 distance_m=0 path=-" % (origin, dest)]
    graph = _adjacency(repository, horizon)
    if origin not in graph:
        raise ProtocolError("NOT_FOUND")
    distances = {origin: 0}
    hops = {origin: 0}
    previous = {}
    visited = set()
    while True:
        node = _pick_node(distances, hops, visited)
        if node is None or node == dest:
            break
        visited.add(node)
        for edge in graph.get(node, []):
            weight = domain.delay_sec(edge, horizon)
            candidate = distances[node] + weight
            candidate_hops = hops[node] + 1
            if edge.dest not in distances or (candidate, candidate_hops) < (distances[edge.dest], hops[edge.dest]):
                distances[edge.dest] = candidate
                hops[edge.dest] = candidate_hops
                previous[edge.dest] = (node, edge)
    if dest not in distances:
        raise ProtocolError("NOT_FOUND")
    path = []
    cursor = dest
    while cursor != origin:
        parent, edge = previous[cursor]
        path.append(edge)
        cursor = parent
    path.reverse()
    distance = 0
    for edge in path:
        distance += edge.length_m
    labels = ">".join(edge.sid for edge in path)
    return ["ROUTE from=%s to=%s segments=%d time_sec=%d distance_m=%d path=%s"
            % (origin, dest, len(path), distances[dest], distance, labels)]


def report(repository, pairs):
    """Filter, multi-key sort, cap, and render an aggregate segment report."""
    lexer.reject_extra(pairs, {"status", "min_congestion", "sort", "limit"})
    wanted_status = lexer.parse_status(pairs, None)
    threshold = lexer.parse_int(pairs, "min_congestion", 0, 10000, False, 0)
    order = pairs.get("sort", "id")
    if order not in ("id", "congestion", "delay", "volume"):
        raise ProtocolError("BOUNDS")
    limit = lexer.parse_int(pairs, "limit", 1, 100, False, 10)
    chosen = []
    for segment in repository.values():
        if wanted_status is not None and segment.status != wanted_status:
            continue
        if domain.congestion_bps(segment, 1) < threshold:
            continue
        chosen.append(segment)
    if order == "id":
        chosen.sort(key=lambda item: item.sid)
    elif order == "volume":
        chosen.sort(key=lambda item: (-item.volume_vph, item.sid))
    elif order == "delay":
        chosen.sort(key=lambda item: (-domain.delay_sec(item, 1), item.sid))
    else:
        chosen.sort(key=lambda item: (-domain.congestion_bps(item, 1), item.sid))
    shown = chosen[:limit]
    return metrics.format_report(repository.values(), len(chosen), shown)
