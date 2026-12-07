"""Undo stack: action records and inverse state replay."""

from store import Unit

MAX_HISTORY = 4096


class History:
    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def push(self, record):
        if len(self.records) >= MAX_HISTORY:
            trimmed = []
            for i in range(1, len(self.records)):
                trimmed.append(self.records[i])
            self.records = trimmed
        self.records.append(record)

    def empty(self):
        return len(self.records) == 0

    def depth(self):
        return len(self.records)


def replay(bf, record):
    """Apply the inverse of one recorded action. Returns True on success."""
    if record is None:
        return False
    tag = record[0]
    if tag == "recruit":
        snapshot = record[1]
        bf.remove(snapshot[0])
        return True
    if tag == "move":
        unit = bf.get(record[1])
        if unit is None:
            return False
        unit.x = record[2]
        unit.y = record[3]
        unit.active = record[4]
        return True
    if tag == "act":
        attacker = bf.get(record[1])
        if attacker is not None:
            attacker.active = record[4]
        snapshot = record[2]
        killed = record[3]
        if snapshot[0] not in bf.units:
            bf.restore(snapshot)
        else:
            target = bf.get(snapshot[0])
            target.hp = snapshot[5]
            target.x = snapshot[3]
            target.y = snapshot[4]
            target.active = snapshot[8]
        if killed:
            bf.kills -= 1
        bf.tick -= 1
        if bf.tick < 0:
            bf.tick = 0
        return True
    return False


def undo(bf, history):
    if history.empty():
        return "ERR EMPTY_HISTORY"
    record = history.records.pop()
    ok = replay(bf, record)
    if not ok:
        return "ERR EMPTY_HISTORY"
    return "OK %d" % bf.tick
