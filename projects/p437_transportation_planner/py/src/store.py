"""Route entity container with ordinal stamping and adjacency cache invalidation."""

from history import History

MIN_DIST = 1
MAX_DIST = 100000
MIN_DUR = 1
MAX_DUR = 100000
MIN_COST = 0
MAX_COST = 1000000


class Route:
    __slots__ = ("rid", "mode", "src", "dst", "dist", "dur", "cost", "seq")

    def __init__(self, rid, mode, src, dst, dist, dur, cost, seq=0):
        self.rid = rid
        self.mode = mode
        self.src = src
        self.dst = dst
        self.dist = dist
        self.dur = dur
        self.cost = cost
        self.seq = seq

    def clone(self):
        return Route(self.rid, self.mode, self.src, self.dst,
                     self.dist, self.dur, self.cost, self.seq)

    def apply_metrics(self, dist, dur, cost):
        self.dist = dist
        self.dur = dur
        self.cost = cost

    def cost_per_min(self):
        if self.dur <= 0:
            return 0
        return (self.dist * 1000) // self.dur


class Store:
    def __init__(self):
        self.routes = {}
        self.stamp = 0
        self.history = History()
        self.graph_rev = 0
        self.graph_cache = None

    def next_stamp(self):
        self.stamp += 1
        return self.stamp

    def count(self):
        return len(self.routes)

    def has(self, rid):
        return rid in self.routes

    def get(self, rid):
        if rid in self.routes:
            return self.routes[rid]
        return None

    def put(self, route):
        self.routes[route.rid] = route
        self.graph_rev += 1
        self.graph_cache = None

    def drop(self, rid):
        if rid not in self.routes:
            return None
        old = self.routes.pop(rid)
        self.graph_rev += 1
        self.graph_cache = None
        return old

    def invalidate(self):
        self.graph_rev += 1
        self.graph_cache = None

    def ids_sorted(self):
        return sorted(self.routes.keys())

    def nodes_sorted(self):
        nodes = []
        for rid in self.ids_sorted():
            route = self.routes[rid]
            if route.src not in nodes:
                nodes.append(route.src)
            if route.dst not in nodes:
                nodes.append(route.dst)
        return sorted(nodes)
