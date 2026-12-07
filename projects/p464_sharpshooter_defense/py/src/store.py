"""State containers, entity indexing and snapshot cloning."""

from parser import MAX_UNITS


class Unit:
    def __init__(self, uid, x, y, rifle_idx, seed):
        self.id = uid
        self.x = x
        self.y = y
        self.rifle_idx = rifle_idx
        self.power = 0
        self.reach = 0
        self.acc = 0
        self.level = 1
        self.kills = 0
        self.shots = 0
        self.hits = 0
        self.seed = seed


class Enemy:
    def __init__(self, eid, x, y, hp):
        self.id = eid
        self.x = x
        self.y = y
        self.hp = hp
        self.max_hp = hp


class State:
    def __init__(self):
        self.inited = False
        self.w = 0
        self.h = 0
        self.base_hp = 0
        self.base_max = 0
        self.credits = 0
        self.tick = 0
        self.spawn_index = 0
        self.next_enemy = 1
        self.units = []
        self.enemies = []
        self.shots = 0
        self.hits = 0
        self.kills = 0
        self.leaks = 0

    def clone(self):
        copy = State()
        copy.inited = self.inited
        copy.w = self.w
        copy.h = self.h
        copy.base_hp = self.base_hp
        copy.base_max = self.base_max
        copy.credits = self.credits
        copy.tick = self.tick
        copy.spawn_index = self.spawn_index
        copy.next_enemy = self.next_enemy
        copy.shots = self.shots
        copy.hits = self.hits
        copy.kills = self.kills
        copy.leaks = self.leaks
        for u in self.units:
            nu = Unit(u.id, u.x, u.y, u.rifle_idx, u.seed)
            nu.power = u.power
            nu.reach = u.reach
            nu.acc = u.acc
            nu.level = u.level
            nu.kills = u.kills
            nu.shots = u.shots
            nu.hits = u.hits
            copy.units.append(nu)
        for e in self.enemies:
            ne = Enemy(e.id, e.x, e.y, e.hp)
            ne.max_hp = e.max_hp
            copy.enemies.append(ne)
        return copy

    def reset(self, w, h, base_hp, credits):
        self.inited = True
        self.w = w
        self.h = h
        self.base_hp = base_hp
        self.base_max = base_hp
        self.credits = credits
        self.tick = 0
        self.spawn_index = 0
        self.next_enemy = 1
        self.units = []
        self.enemies = []
        self.shots = 0
        self.hits = 0
        self.kills = 0
        self.leaks = 0

    def find_unit(self, uid):
        for u in self.units:
            if u.id == uid:
                return u
        return None

    def find_enemy(self, eid):
        for e in self.enemies:
            if e.id == eid:
                return e
        return None

    def tile_taken(self, x, y):
        for u in self.units:
            if u.x == x and u.y == y:
                return True
        return False

    def at_capacity(self):
        return len(self.units) >= MAX_UNITS


def new_state():
    """Construct the engine state used by every command handler."""
    return State()
