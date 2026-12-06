"""In-memory road inventory with active-record lookup and capacity rules."""

MAX_ROADS = 4096
MIN_NODE = 1
MAX_NODE = 1000


class Road:
    __slots__ = ("road_id", "src", "dst", "distance", "speed", "congestion", "accidents", "active")

    def __init__(self, road_id, src, dst, distance, speed, congestion, accidents):
        self.road_id = road_id
        self.src = src
        self.dst = dst
        self.distance = distance
        self.speed = speed
        self.congestion = congestion
        self.accidents = accidents
        self.active = True


class Store:
    def __init__(self):
        self.roads = []
        self.by_id = {}

    def find(self, road_id):
        road = self.by_id.get(road_id)
        if road is not None and road.active:
            return road
        return None

    def find_any(self, road_id):
        for road in reversed(self.roads):
            if road.road_id == road_id:
                return road
        return None

    def add(self, road):
        self.roads.append(road)
        self.by_id[road.road_id] = road
        return road

    def deactivate(self, road):
        road.active = False
        if self.by_id.get(road.road_id) is road:
            del self.by_id[road.road_id]

    def activate(self, road):
        road.active = True
        self.by_id[road.road_id] = road

    def active_roads(self):
        return [road for road in self.roads if road.active]

    def outgoing(self, node):
        return [road for road in self.roads if road.active and road.src == node]

    def active_count(self):
        return sum(1 for road in self.roads if road.active)
