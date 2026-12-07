"""Core class registry and party container."""

MAX_CLASSES = 64


class ClassItem:
    __slots__ = ("cid", "name", "role", "atk", "dfn", "util", "cost")

    def __init__(self, cid, name, role, atk, dfn, util, cost):
        self.cid = cid
        self.name = name
        self.role = role
        self.atk = atk
        self.dfn = dfn
        self.util = util
        self.cost = cost


class Store:
    def __init__(self, cap=4):
        self.cap = 4
        self.classes = []
        self.party = []
        self.reset(cap)

    def reset(self, cap):
        self.cap = cap
        self.classes = []
        self.party = []

    def find(self, cid):
        for item in self.classes:
            if item.cid == cid:
                return item
        return None

    def class_count(self):
        return len(self.classes)

    def party_size(self):
        return len(self.party)

    def party_index(self, cid):
        for index in range(len(self.party)):
            if self.party[index] == cid:
                return index
        return -1

    def party_members(self):
        members = []
        for cid in self.party:
            item = self.find(cid)
            if item is not None:
                members.append(item)
        return members

    def add_class(self, item):
        if len(self.classes) >= MAX_CLASSES:
            return False
        self.classes.append(item)
        return True

    def insert_party(self, cid, index):
        if len(self.party) >= self.cap:
            return False
        position = index
        if position < 0 or position > len(self.party):
            position = len(self.party)
        self.party.insert(position, cid)
        return True
