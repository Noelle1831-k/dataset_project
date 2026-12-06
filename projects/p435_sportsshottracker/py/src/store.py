class Store:
    def __init__(self):
        self.shots = {}
        self.next_seq = 1

    def find(self, ident):
        return self.shots.get(ident)

    def insert(self, shot):
        if shot["id"] in self.shots:
            return False
        self.shots[shot["id"]] = shot
        return True

    def remove(self, ident):
        if ident not in self.shots:
            return None
        return self.shots.pop(ident)

    def restore(self, shot):
        self.shots[shot["id"]] = dict(shot)

    def active(self):
        return list(self.shots.values())

    def next_sequence(self):
        value = self.next_seq
        self.next_seq += 1
        return value

    def count(self):
        return len(self.shots)


def make_shot(values, sequence):
    shot = dict(values)
    shot["seq"] = sequence
    return shot


def points_for_type(type_code):
    if type_code == 1:
        return 3
    if type_code == 2:
        return 1
    return 2


def zone_name(distance):
    if distance <= 3:
        return "PAINT"
    if distance <= 15:
        return "MID"
    if distance <= 23:
        return "LONG"
    return "DEEP"
