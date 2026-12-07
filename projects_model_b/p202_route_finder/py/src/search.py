"""Predicate filtering, deterministic rankings and weighted route search."""
import heapq


def edge_weight(road, mode):
    """Return the non-negative integer weight for one routing mode."""
    if mode == "distance":
        return road.distance
    if mode == "time":
        return road.distance * (100 + road.traffic)
    return road.distance * (101 - road.quality)


def find_route(repository, start, goal, mode):
    """Dijkstra with (cost, hops, road-id sequence) tie-breaking."""
    if start == goal:
        return {"cost": 0, "distance": 0, "hops": 0, "nodes": [start]}
    best_cost = {start: 0}
    best_hops = {start: 0}
    best_path = {start: ()}
    queue = [(0, 0, (), start)]
    while queue:
        cost, hops, path, node = heapq.heappop(queue)
        if (cost != best_cost.get(node) or hops != best_hops.get(node)
                or path != best_path.get(node)):
            continue
        if node == goal:
            break
        for road in repository.outgoing(node):
            nxt = road.dst
            ncost = cost + edge_weight(road, mode)
            nhops = hops + 1
            npath = path + (road.rid,)
            previous = (best_cost.get(nxt), best_hops.get(nxt), best_path.get(nxt))
            if nxt not in best_cost or (ncost, nhops, npath) < previous:
                best_cost[nxt] = ncost
                best_hops[nxt] = nhops
                best_path[nxt] = npath
                heapq.heappush(queue, (ncost, nhops, npath, nxt))
    if goal not in best_cost:
        return None
    edges = [repository.find(rid) for rid in best_path[goal]]
    nodes = [start]
    total_distance = 0
    for road in edges:
        nodes.append(road.dst)
        total_distance += road.distance
    return {"cost": best_cost[goal], "distance": total_distance,
            "hops": best_hops[goal], "nodes": nodes}


def filter_roads(repository, criteria):
    """Apply inclusive predicates and the canonical quality-first order."""
    rows = []
    for road in repository.all_roads():
        if criteria["from_node"] is not None and road.src != criteria["from_node"]:
            continue
        if criteria["to_node"] is not None and road.dst != criteria["to_node"]:
            continue
        if road.quality < criteria["min_quality"]:
            continue
        if road.traffic > criteria["max_traffic"]:
            continue
        rows.append(road)
    rows.sort(key=lambda road: (-road.quality, road.traffic,
                                road.distance, road.rid))
    return rows[:criteria["limit"]]


def efficiency_score(road):
    """Scaled inverse travel burden, using floor division."""
    return 1000000 // (road.distance * (100 + road.traffic))


def score_for_mode(road, mode):
    if mode == "quality":
        return road.quality
    if mode == "speed":
        return 100 - road.traffic
    return efficiency_score(road)


def leaderboard(repository, mode, limit):
    """Rank edges by score then stable domain tie-breakers."""
    items = [{"road": road, "score": score_for_mode(road, mode)}
             for road in repository.all_roads()]
    items.sort(key=lambda item: (-item["score"], -item["road"].quality,
                                 item["road"].traffic, item["road"].distance,
                                 item["road"].rid))
    return items[:limit]
