"""City container: grid indexing, entity lookup, cloning and road BFS."""
from parser import MAX_BUILDINGS

ROAD_CODE = 4
SERVED_RANGE = 4


class City:
    def __init__(self, width, height, budget, tax):
        self.w = width
        self.h = height
        self.budget = budget
        self.tax = tax
        self.tick = 0
        self.next_id = 1
        self.total_rev = 0
        self.total_upk = 0
        self.buildings = []
        self.grid = [0] * (width * height)

    def index(self, x, y):
        return y * self.w + x

    def cell(self, x, y):
        if x < 0 or y < 0 or x >= self.w or y >= self.h:
            return -1
        return self.grid[y * self.w + x]

    def find(self, bid):
        for item in self.buildings:
            if item["id"] == bid:
                return item
        return None

    def count(self):
        return len(self.buildings)


def make_city(width, height, budget, tax):
    return City(width, height, budget, tax)


def place_building(city, btype, x, y, level):
    """Insert a new building, registering it in the occupancy grid."""
    if len(city.buildings) >= MAX_BUILDINGS:
        return None
    item = {"id": city.next_id, "type": btype, "x": x, "y": y, "level": level}
    city.next_id = city.next_id + 1
    city.buildings.append(item)
    city.grid[city.index(x, y)] = item["id"]
    return item


def remove_building(city, bid):
    """Detach a building and free its cell; returns the removed record."""
    item = city.find(bid)
    if item is None:
        return None
    city.grid[city.index(item["x"], item["y"])] = 0
    kept = []
    for other in city.buildings:
        if other["id"] != bid:
            kept.append(other)
    city.buildings = kept
    return item


def clone_city(city):
    """Deep enough copy for the undo stack (grid and records are value copies)."""
    copy = City(city.w, city.h, city.budget, city.tax)
    copy.tick = city.tick
    copy.next_id = city.next_id
    copy.total_rev = city.total_rev
    copy.total_upk = city.total_upk
    copy.buildings = []
    for item in city.buildings:
        copy.buildings.append(dict(item))
    copy.grid = list(city.grid)
    return copy


def restore_city(city, snapshot):
    """Overwrite a live city in place so callers keep their reference."""
    city.w = snapshot.w
    city.h = snapshot.h
    city.budget = snapshot.budget
    city.tax = snapshot.tax
    city.tick = snapshot.tick
    city.next_id = snapshot.next_id
    city.total_rev = snapshot.total_rev
    city.total_upk = snapshot.total_upk
    city.buildings = [dict(item) for item in snapshot.buildings]
    city.grid = list(snapshot.grid)


def road_distances(city):
    """Multi-source BFS from every road cell across empty cells only."""
    total = city.w * city.h
    dist = [-1] * total
    queue = []
    for item in city.buildings:
        if item["type"] == ROAD_CODE:
            idx = city.index(item["x"], item["y"])
            dist[idx] = 0
            queue.append(idx)
    head = 0
    while head < len(queue):
        cur = queue[head]
        head = head + 1
        cx = cur % city.w
        cy = cur // city.w
        step = dist[cur] + 1
        if cx > 0:
            head_step(city, dist, queue, cur - 1, step)
        if cx + 1 < city.w:
            head_step(city, dist, queue, cur + 1, step)
        if cy > 0:
            head_step(city, dist, queue, cur - city.w, step)
        if cy + 1 < city.h:
            head_step(city, dist, queue, cur + city.w, step)
    return dist


def head_step(city, dist, queue, idx, step):
    """Expand one BFS frontier cell when it is empty and unvisited."""
    if dist[idx] >= 0:
        return
    if city.grid[idx] != 0:
        return
    dist[idx] = step
    queue.append(idx)


def building_distance(city, dist, item):
    """Distance of a building to the road network, -1 when fully cut off."""
    if item["type"] == ROAD_CODE:
        return 0
    x = item["x"]
    y = item["y"]
    best = -1
    neighbours = [(x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)]
    for nx, ny in neighbours:
        if nx < 0 or ny < 0 or nx >= city.w or ny >= city.h:
            continue
        value = dist[ny * city.w + nx]
        if value < 0:
            continue
        if best < 0 or value < best:
            best = value
    if best < 0:
        return -1
    return best + 1
