STATUS_UNEXPLORED = 0
STATUS_CLEARED = 1
STATUS_FAILED = 2
STATUS_NAMES = ("unexplored", "cleared", "failed")
HISTORY_LIMIT = 1024


class Room:
    __slots__ = ("rid", "depth", "threat", "reward", "status")

    def __init__(self, rid, depth, threat, reward, status=STATUS_UNEXPLORED):
        self.rid = rid
        self.depth = depth
        self.threat = threat
        self.reward = reward
        self.status = status

    def clone(self):
        return Room(self.rid, self.depth, self.threat, self.reward, self.status)


class Game:
    def __init__(self):
        self.ready = False
        self.gold = 0
        self.hp = 0
        self.capacity = 0
        self.dead = False
        self.rooms = []
        self.history = []

    def reset(self, gold, hp, capacity):
        self.ready = True
        self.gold = gold
        self.hp = hp
        self.capacity = capacity
        self.dead = False
        self.rooms = []
        self.history = []

    def find(self, rid):
        for room in self.rooms:
            if room.rid == rid:
                return room
        return None

    def insert(self, room):
        index = 0
        while index < len(self.rooms) and self.rooms[index].rid < room.rid:
            index += 1
        if index < len(self.rooms) and self.rooms[index].rid == room.rid:
            return False
        self.rooms.insert(index, room)
        return True

    def remove(self, rid):
        for index, room in enumerate(self.rooms):
            if room.rid == rid:
                self.rooms.pop(index)
                return room
        return None

    def count(self, status):
        total = 0
        for room in self.rooms:
            if room.status == status:
                total += 1
        return total
