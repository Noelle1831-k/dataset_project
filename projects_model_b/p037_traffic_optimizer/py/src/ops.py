"""Stateful road mutations, traffic policy and Dijkstra routing."""
import heapq
from domain import build_road
from lexer import decode_id, decode_int, decode_mode, parse_kv

REGISTER_KEYS = {"id", "from", "to", "distance", "base", "lanes"}
UPDATE_KEYS = {"id", "flow", "accidents", "closed"}


def register(registry, args):
    """Create a road from key=value arguments."""
    kv = parse_kv(args, REGISTER_KEYS)
    road_id = decode_id(kv.get("id"))
    source = decode_id(kv.get("from"))
    target = decode_id(kv.get("to"))
    road = build_road((road_id, source, target, decode_int(kv.get("distance"), 1, 10**9),
                       decode_int(kv.get("base"), 1, 10**6),
                       decode_int(kv.get("lanes"), 1, 20)))
    registry.add(road)
    return [f"OK REGISTER id={road_id}"]


def update(registry, args):
    """Mutate live traffic state and emit the policy alert."""
    kv = parse_kv(args, UPDATE_KEYS)
    road = registry.get(decode_id(kv.get("id")))
    flow = decode_int(kv.get("flow"), 0, 10**9)
    accidents = decode_int(kv.get("accidents"), 0, 100)
    closed = decode_int(kv.get("closed"), 0, 1)
    road.flow, road.accidents, road.closed = flow, accidents, bool(closed)
    return [f"OK UPDATE id={road.road_id} congestion_bps={road.congestion_bps()} "
            f"minutes={road.minutes()} alert={road.alert()}"]


def remove(registry, args):
    """Remove one road."""
    if len(args) != 1:
        raise ValueError("SYNTAX")
    registry.remove(decode_id(args[0]))
    return [f"OK REMOVE id={args[0]}"]


def edge_cost(road, mode):
    """Return mode-specific non-negative integer edge cost."""
    if mode == "shortest":
        return road.distance
    if mode == "balanced":
        return road.distance // 10 + road.minutes() * 3
    return road.minutes()


def route(registry, args):
    """Compute a deterministic lexicographic shortest path."""
    kv = parse_kv(args, {"from", "to", "mode"})
    start = decode_id(kv.get("from"))
    goal = decode_id(kv.get("to"))
    mode = decode_mode(kv.get("mode"))
    if start == goal:
        return [f"OK ROUTE mode={mode} cost=0 distance=0 minutes=0 roads=-"]
    outgoing = {}
    for road in registry.ordered():
        if not road.closed:
            outgoing.setdefault(road.source, []).append(road)
    initial = (0, 0, 0, "", start)
    heap = [initial]
    best = {start: initial}
    settled = set()
    while heap:
        cost, dist, mins, path, node = heapq.heappop(heap)
        if node in settled:
            continue
        settled.add(node)
        if node == goal:
            roads = path if path else "-"
            return [f"OK ROUTE mode={mode} cost={cost} distance={dist} "
                    f"minutes={mins} roads={roads}"]
        for road in outgoing.get(node, []):
            next_path = road.road_id if not path else path + "|" + road.road_id
            candidate = (cost + edge_cost(road, mode), dist + road.distance,
                         mins + road.minutes(), next_path, road.target)
            if road.target not in settled and (road.target not in best or candidate < best[road.target]):
                best[road.target] = candidate
                heapq.heappush(heap, candidate)
    raise ValueError("NO_ROUTE")
