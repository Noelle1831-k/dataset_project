"""Entity definitions and the in-memory strategy store."""


class Strategy:
    __slots__ = ("sid", "name", "lane", "power", "games", "wins", "turns")

    def __init__(self, sid, name, lane, power):
        self.sid = sid
        self.name = name
        self.lane = lane
        self.power = power
        self.games = 0
        self.wins = 0
        self.turns = 0

    def snapshot(self):
        return {
            "sid": self.sid,
            "name": self.name,
            "lane": self.lane,
            "power": self.power,
            "games": self.games,
            "wins": self.wins,
            "turns": self.turns,
        }

    def restore(self, snap):
        self.lane = snap["lane"]
        self.power = snap["power"]
        self.games = snap["games"]
        self.wins = snap["wins"]
        self.turns = snap["turns"]


class Store:
    def __init__(self):
        self.lanes = 4
        self.capacity = 128
        self.items = {}

    def reset(self, lanes, capacity):
        self.lanes = lanes
        self.capacity = capacity
        self.items = {}

    def count(self):
        return len(self.items)

    def get(self, sid):
        return self.items.get(sid)

    def has(self, sid):
        return sid in self.items

    def add(self, strat):
        if len(self.items) >= self.capacity:
            return "ERR CAPACITY"
        if strat.sid in self.items:
            return "ERR DUP_ID"
        self.items[strat.sid] = strat
        return None

    def insert(self, strat):
        self.items[strat.sid] = strat

    def remove(self, sid):
        self.items.pop(sid, None)

    def ordered(self):
        keys = sorted(self.items.keys())
        result = []
        for key in keys:
            result.append(self.items[key])
        return result

    def total_power(self):
        acc = 0
        for strat in self.items.values():
            acc += strat.power
        return acc
