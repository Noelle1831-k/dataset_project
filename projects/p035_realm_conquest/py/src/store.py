MAX_REALMS = 600
HISTORY_MAX = 1000
UNIT_LIMIT = 100000


class Realm:
    __slots__ = ("rid", "name", "terrain", "owner", "troops", "gold", "defense")

    def __init__(self, rid, name, terrain, owner, troops, gold, defense):
        self.rid = rid
        self.name = name
        self.terrain = terrain
        self.owner = owner
        self.troops = troops
        self.gold = gold
        self.defense = defense

    def fields(self):
        return (self.rid, self.name, self.terrain, self.owner,
                self.troops, self.gold, self.defense)


class Store:
    def __init__(self):
        self.active = False
        self.realms = []
        self.turn = 0
        self.history = []

    def reset(self):
        self.active = True
        self.realms = []
        self.turn = 0
        self.history = []

    def find(self, rid):
        for realm in self.realms:
            if realm.rid == rid:
                return realm
        return None

    def add(self, realm):
        if len(self.realms) >= MAX_REALMS:
            return False
        self.realms.append(realm)
        return True

    def snapshot(self):
        return (self.turn, [realm.fields() for realm in self.realms])

    def remember(self):
        if len(self.history) >= HISTORY_MAX:
            self.history.pop(0)
        self.history.append(self.snapshot())

    def restore(self):
        if not self.history:
            return False
        turn, rows = self.history.pop()
        self.turn = turn
        self.realms = [Realm(*row) for row in rows]
        return True
