"""Entity representation and the ID-ordered in-memory journal store."""

MAX_ITEMS = 10000


class Entity:
    def __init__(self, ident, kind, habitat, rarity, count, name):
        self.id = ident
        self.kind = kind
        self.habitat = habitat
        self.rarity = rarity
        self.count = count
        self.name = name

    def clone(self):
        return Entity(self.id, self.kind, self.habitat,
                      self.rarity, self.count, self.name)


class Store:
    def __init__(self):
        self.items = []
        self.next_id = 1

    def size(self):
        return len(self.items)

    def find_index(self, ident):
        """Binary search over the always-sorted vector."""
        low = 0
        high = len(self.items) - 1
        while low <= high:
            middle = (low + high) // 2
            current = self.items[middle]
            if current.id == ident:
                return middle
            if current.id < ident:
                low = middle + 1
            else:
                high = middle - 1
        return -1

    def find(self, ident):
        index = self.find_index(ident)
        if index < 0:
            return None
        return self.items[index]

    def add(self, kind, habitat, rarity, count, name):
        if len(self.items) >= MAX_ITEMS:
            return None
        entity = Entity(self.next_id, kind, habitat, rarity, count, name)
        self.next_id += 1
        self.items.append(entity)
        return entity

    def remove_index(self, index):
        if index < 0 or index >= len(self.items):
            return None
        entity = self.items.pop(index)
        return entity

    def insert_index(self, index, entity):
        if index < 0:
            index = 0
        if index > len(self.items):
            index = len(self.items)
        self.items.insert(index, entity.clone())
        if self.next_id <= entity.id:
            self.next_id = entity.id + 1

    def replace(self, index, entity):
        self.items[index] = entity.clone()
