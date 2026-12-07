"""Filtering, bounded graph search and itinerary planning over route edges."""

MAX_HOPS = 8
EXPANSION_LIMIT = 50000


def by_mode(state, mode):
    """Return matching routes ordered by identifier ascending."""
    picked = []
    for rid in state.ids_sorted():
        route = state.routes[rid]
        if mode == "ALL" or route.mode == mode:
            picked.append(route)
    return picked


def by_duration(state, max_min):
    """Range scan for routes that fit inside a duration ceiling."""
    picked = []
    for rid in state.ids_sorted():
        route = state.routes[rid]
        if route.dur <= max_min:
            picked.append(route)
    return picked


def adjacency(state):
    cached = state.graph_cache
    if cached is not None and cached[0] == state.graph_rev:
        return cached[1]
    table = {}
    for rid in state.ids_sorted():
        route = state.routes[rid]
        if route.src not in table:
            table[route.src] = []
        table[route.src].append(route)
    for key in table:
        table[key].sort(key=lambda r: (r.dur, r.cost, r.rid))
    state.graph_cache = (state.graph_rev, table)
    return table


class Search:
    def __init__(self, table, dst, max_min, budget):
        self.table = table
        self.dst = dst
        self.max_min = max_min
        self.budget = budget
        self.best = None
        self.explored = 0
        self.visited = {}

    def walk(self, node, hops, cost, dur, path):
        if self.explored >= EXPANSION_LIMIT:
            return
        if node == self.dst and hops > 0:
            key = (cost, dur, hops, ",".join(path))
            if self.best is None or key < self.best:
                self.best = key
            return
        if hops >= MAX_HOPS:
            return
        edges = self.table.get(node)
        if edges is None:
            return
        for route in edges:
            if self.explored >= EXPANSION_LIMIT:
                break
            self.explored += 1
            next_cost = cost + route.cost
            next_dur = dur + route.dur
            if next_cost > self.budget or next_dur > self.max_min:
                continue
            if route.dst in self.visited:
                continue
            self.visited[route.dst] = True
            path.append(route.rid)
            self.walk(route.dst, hops + 1, next_cost, next_dur, path)
            path.pop()
            del self.visited[route.dst]


def plan_trip(state, src, dst, max_min, budget):
    src = src.upper()
    dst = dst.upper()
    if src == dst:
        return "OK PLAN 0 0 0 -"
    search = Search(adjacency(state), dst, max_min, budget)
    search.visited[src] = True
    search.walk(src, 0, 0, 0, [])
    best = search.best
    if best is None:
        return "ERR NO_ROUTE"
    return "OK PLAN " + str(best[2]) + " " + str(best[0]) + " " + str(best[1]) + " " + best[3]


def preview_edges(state, node, limit):
    """List the cheapest outgoing edge identifiers from a node (inspection aid)."""
    table = adjacency(state)
    edges = table.get(node.upper())
    if edges is None:
        return []
    ordered = sorted(edges, key=lambda r: (r.cost, r.rid))
    return ordered[:limit]
