MAX_ROADS = 2000

class Store:
    def __init__(self):
        self.roads = {}

    def get(self, road_id):
        return self.roads.get(road_id)

    def put(self, road):
        self.roads[road["id"]] = road

    def remove(self, road_id):
        return self.roads.pop(road_id, None)

    def all(self):
        return list(self.roads.values())

    def count(self):
        return len(self.roads)

    def node_ids(self):
        nodes = set()
        for road in self.roads.values():
            nodes.add(road["a"])
            nodes.add(road["b"])
        return sorted(nodes)

    def sorted_roads(self):
        return sorted(self.roads.values(), key=lambda road: road["id"])

    def adjacency(self):
        graph = {}
        for road in self.sorted_roads():
            graph.setdefault(road["a"], []).append((road["b"], road))
            graph.setdefault(road["b"], []).append((road["a"], road))
        return graph
