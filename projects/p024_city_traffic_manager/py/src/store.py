"""City container: roads, signal table, budget and simulation counters."""


class City:
    """Mutable world state shared by every command handler."""

    def __init__(self):
        self.initialized = False
        self.budget = 0
        self.tick = 0
        self.roads = []
        self.signals = {}
        self.arrived = 0
        self.moved = 0
        self.delay = 0
        self.peak = 0

    def reset(self, budget):
        self.initialized = True
        self.budget = budget
        self.tick = 0
        self.roads = []
        self.signals = {}
        self.arrived = 0
        self.moved = 0
        self.delay = 0
        self.peak = 0

    def road_index(self, road_id):
        """Linear index scan; -1 signals an absent road."""
        index = 0
        while index < len(self.roads):
            if self.roads[index]["id"] == road_id:
                return index
            index += 1
        return -1

    def road(self, road_id):
        index = self.road_index(road_id)
        if index < 0:
            return None
        return self.roads[index]

    def add_road(self, road):
        self.roads.append(road)
        return len(self.roads) - 1

    def drop_road(self, index):
        del self.roads[index]

    def insert_road(self, index, road):
        self.roads.insert(index, road)

    def set_signal(self, node, green, cycle):
        self.signals[node] = {"green": green, "cycle": cycle}

    def signal(self, node):
        return self.signals.get(node)

    def clear_signal(self, node):
        if node in self.signals:
            del self.signals[node]

    def flush_road(self):
        """Factory for a freshly built road with empty live counters."""
        return {"id": "", "src": "", "dst": "", "cap": 0, "demand": 0,
                "cost": 0, "queue": 0, "flow": 0, "moved": 0}

    def total_queued(self):
        total = 0
        for road in self.roads:
            total += road["queue"]
        return total

    def record_peak(self):
        waiting = self.total_queued()
        if waiting > self.peak:
            self.peak = waiting
        return waiting
