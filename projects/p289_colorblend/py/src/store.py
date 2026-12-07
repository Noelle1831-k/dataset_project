MAX_STOPS = 256


class Stop:
    __slots__ = ("sid", "pos", "r", "g", "b", "a")

    def __init__(self, sid, pos, r, g, b, a):
        self.sid = sid
        self.pos = pos
        self.r = r
        self.g = g
        self.b = b
        self.a = a

    def copy(self):
        return Stop(self.sid, self.pos, self.r, self.g, self.b, self.a)

    def field(self, name):
        if name == "p":
            return self.pos
        if name == "r":
            return self.r
        if name == "g":
            return self.g
        if name == "b":
            return self.b
        return self.a

    def set_field(self, name, value):
        if name == "p":
            self.pos = value
        elif name == "r":
            self.r = value
        elif name == "g":
            self.g = value
        elif name == "b":
            self.b = value
        else:
            self.a = value


class Store:
    def __init__(self):
        self.items = []

    def clone(self):
        return [item.copy() for item in self.items]

    def restore(self, snapshot):
        self.items = [item.copy() for item in snapshot]

    def find(self, sid):
        for index, item in enumerate(self.items):
            if item.sid == sid:
                return index
        return -1

    def add(self, stop):
        if len(self.items) >= MAX_STOPS:
            return False
        if self.find(stop.sid) >= 0:
            return False
        self.items.append(stop)
        return True

    def remove(self, sid):
        index = self.find(sid)
        if index < 0:
            return False
        del self.items[index]
        return True

    def ordered(self):
        return sorted(self.items, key=lambda item: (item.pos, item.sid))
