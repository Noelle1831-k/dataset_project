"""Road listings and weighted shortest-path routing."""

import heapq

from parser import exact_args, valid_id
from store import incident_roads, node_exists, sorted_roads


def edge_cost(road, mode):
    length = road["length"]
    flow = road["flow"]
    accident = road["accident"]
    missing = 10000 - road["quality"]
    if mode == "fast":
        return length * 10 + flow // 50 + accident * 600 + missing // 10
    if mode == "safe":
        return length * 12 + flow // 100 + accident * 3000 + missing * 3
    return length * 8 + flow // 30 + accident * 1500 + missing * 2


def route_cost(state, start, finish, mode):
    adjacency = {}
    for road in sorted_roads(state):
        left = road["a"]
        right = road["b"]
        weight = edge_cost(road, mode)
        adjacency.setdefault(left, []).append((right, weight))
        adjacency.setdefault(right, []).append((left, weight))
    distances = {start: 0}
    queue = [(0, start)]
    while queue:
        cost, node = heapq.heappop(queue)
        if cost != distances.get(node):
            continue
        if node == finish:
            return cost
        for neighbor, weight in adjacency.get(node, []):
            candidate = cost + weight
            if neighbor not in distances or candidate < distances[neighbor]:
                distances[neighbor] = candidate
                heapq.heappush(queue, (candidate, neighbor))
    return None


def command_route(state, args):
    if not exact_args(args, 3):
        return ["ERR ARGS"]
    start, finish, mode_text = args
    if not valid_id(start) or not valid_id(finish):
        return ["ERR ID"]
    mode = mode_text.lower()
    if mode not in ("fast", "safe", "eco"):
        return ["ERR MODE"]
    if not node_exists(state, start) or not node_exists(state, finish):
        return ["ERR UNKNOWN_NODE"]
    if start == finish:
        return ["ROUTE 0"]
    cost = route_cost(state, start, finish, mode)
    if cost is None:
        return ["ERR NO_ROUTE"]
    return ["ROUTE " + str(cost)]


def format_road(road):
    return "ROAD " + " ".join([
        road["id"], road["a"], road["b"], str(road["length"]),
        str(road["quality"]), str(road["flow"]), str(road["accident"]),
    ])


def command_list(state, args):
    if len(args) > 1:
        return ["ERR ARGS"]
    if not args:
        rows = sorted_roads(state)
    else:
        if not valid_id(args[0]):
            return ["ERR ID"]
        rows = incident_roads(state, args[0])
    output = [format_road(road) for road in rows]
    output.append("END")
    return output
