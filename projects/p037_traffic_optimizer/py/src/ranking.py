"""Exact integer edge costs, deterministic shortest-path search, and top alternatives."""

import heapq

from parser import argument_count, in_range, parse_int, valid_mode
from store import MAX_NODE

INF = 10 ** 30


def edge_time(road):
    effective = road.speed * (10 - road.congestion) // 10
    if effective < 1:
        effective = 1
    free_flow = (road.distance * 3600 + effective - 1) // effective
    return free_flow + 300 * road.accidents


def edge_cost(road, mode):
    if mode == "shortest":
        return road.distance
    if mode == "balanced":
        return road.distance * 100 + edge_time(road)
    return edge_time(road)


def best_route(store, start, finish, mode):
    if start == finish:
        return {"cost": 0, "distance": 0, "time": 0, "hops": 0, "path": str(start), "roads": []}
    costs = [INF] * (MAX_NODE + 1)
    hops = [INF] * (MAX_NODE + 1)
    paths = [""] * (MAX_NODE + 1)
    previous = [0] * (MAX_NODE + 1)
    previous_road = [0] * (MAX_NODE + 1)
    costs[start] = 0
    hops[start] = 0
    paths[start] = str(start)
    queue = [(0, 0, str(start), start)]
    while queue:
        cost, count, text, node = heapq.heappop(queue)
        if cost != costs[node] or count != hops[node] or text != paths[node]:
            continue
        if node == finish:
            break
        for road in store.roads:
            if not road.active or road.src != node:
                continue
            target = road.dst
            new_cost = cost + edge_cost(road, mode)
            new_hops = count + 1
            new_text = text + ">" + str(target)
            if (new_cost, new_hops, new_text) < (costs[target], hops[target], paths[target]):
                costs[target] = new_cost
                hops[target] = new_hops
                paths[target] = new_text
                previous[target] = node
                previous_road[target] = road.road_id
                heapq.heappush(queue, (new_cost, new_hops, new_text, target))
    if costs[finish] == INF:
        return None
    road_ids = []
    total_distance = 0
    total_time = 0
    cursor = finish
    while cursor != start:
        road_id = previous_road[cursor]
        road = store.find(road_id)
        if road is None:
            return None
        road_ids.append(road_id)
        total_distance += road.distance
        total_time += edge_time(road)
        cursor = previous[cursor]
    road_ids.reverse()
    return {
        "cost": costs[finish],
        "distance": total_distance,
        "time": total_time,
        "hops": hops[finish],
        "path": paths[finish],
        "roads": road_ids,
    }


def _request(args):
    if not argument_count(args, 3):
        return None, "ERR ARGS"
    first = parse_int(args[0])
    second = parse_int(args[1])
    if first is None or second is None:
        return None, "ERR ARGS"
    if not in_range(first, 1, MAX_NODE) or not in_range(second, 1, MAX_NODE):
        return None, "ERR RANGE"
    if not valid_mode(args[2]):
        return None, "ERR MODE"
    return (first, second, args[2]), None


def cmd_route(store, args):
    request, error = _request(args)
    if error is not None:
        return error
    start, finish, mode = request
    route = best_route(store, start, finish, mode)
    if route is None:
        return "ERR NOPATH"
    return "ROUTE {0} {1} {2} {3}".format(route["cost"], route["distance"], route["time"], route["path"])


def cmd_alt(store, args):
    request, error = _request(args)
    if error is not None:
        return error
    start, finish, mode = request
    best = best_route(store, start, finish, mode)
    if best is None:
        return "ERR NOPATH"
    candidates = []
    seen = {best["path"]}
    for road_id in best["roads"]:
        road = store.find(road_id)
        if road is None:
            continue
        road.active = False
        alternative = best_route(store, start, finish, mode)
        road.active = True
        if alternative is not None and alternative["path"] not in seen:
            seen.add(alternative["path"])
            candidates.append(alternative)
    candidates.sort(key=lambda item: (item["cost"], item["hops"], item["path"]))
    selected = candidates[:2]
    result = ["ALT " + str(len(selected))]
    for route in selected:
        result.append(
            " {0} {1} {2} {3}".format(route["cost"], route["distance"], route["time"], route["path"])
        )
    return "".join(result)
