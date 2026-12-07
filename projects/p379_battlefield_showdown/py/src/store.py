"""Unit container, identifier index and battlefield state initialization."""

from parser import parse_ranged


class Unit:
    """A single combatant with immutable identity and mutable combat stats."""

    def __init__(self, uid, team, hp, atk):
        self.uid = uid
        self.team = team
        self.hp = hp
        self.max_hp = hp
        self.atk = atk
        self.kills = 0
        self.alive = True

    def copy(self):
        clone = Unit(self.uid, self.team, self.hp, self.atk)
        clone.max_hp = self.max_hp
        clone.kills = self.kills
        clone.alive = self.alive
        return clone

    def is_alive(self):
        return self.alive and self.hp > 0


class Arena:
    """Ordered unit list plus a hash index for O(1) identity lookups."""

    def __init__(self):
        self.capacity = 0
        self.order = []
        self.index = {}
        self.damage_total = 0
        self.initialized = False

    def reset(self, capacity):
        self.capacity = capacity
        self.order = []
        self.index = {}
        self.damage_total = 0
        self.initialized = True

    def size(self):
        return len(self.order)

    def full(self):
        return len(self.order) >= self.capacity

    def find(self, uid):
        if uid in self.index:
            return self.index[uid]
        return None

    def insert(self, unit):
        if self.find(unit.uid) is not None:
            return False
        if self.full():
            return False
        self.index[unit.uid] = unit
        self.order.append(unit)
        return True

    def snapshot(self):
        """Deep copy the mutable state so UNDO can restore it verbatim."""
        units = []
        for unit in self.order:
            units.append(unit.copy())
        return {
            "units": units,
            "damage_total": self.damage_total,
            "capacity": self.capacity,
        }

    def restore(self, snap):
        self.capacity = snap["capacity"]
        self.damage_total = snap["damage_total"]
        self.order = [unit.copy() for unit in snap["units"]]
        self.index = {}
        for unit in self.order:
            self.index[unit.uid] = unit


def cmd_init(arena, history, tokens):
    """Reset the battlefield to an empty arena with a fixed unit capacity."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ok, capacity = parse_ranged(tokens[1], 1, 500)
    if not ok:
        return ["ERR ARG"]
    arena.reset(capacity)
    history.clear()
    return ["OK INIT " + str(capacity)]
