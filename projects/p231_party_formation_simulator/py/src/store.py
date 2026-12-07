"""Roster container, id index and state initialisation."""
from parser import MAX_HEROES, ROLES


class Hero:
    """One roster member with its combat attributes."""

    def __init__(self, hid, role, atk, dfn, util, name):
        self.hid = hid
        self.role = role
        self.atk = atk
        self.dfn = dfn
        self.util = util
        self.name = name

    def total(self):
        return self.atk + self.dfn + self.util

    def copy(self):
        return Hero(self.hid, self.role, self.atk, self.dfn, self.util, self.name)


class Store:
    """Holds the roster plus the currently selected formation."""

    def __init__(self):
        self.heroes = []
        self.index = {}
        self.formation = None
        self.formation_score = 0

    def reset(self):
        self.heroes = []
        self.index = {}
        self.clear_formation()

    def clear_formation(self):
        self.formation = None
        self.formation_score = 0

    def count(self):
        return len(self.heroes)

    def find(self, hid):
        pos = self.index.get(hid)
        if pos is None:
            return None
        return self.heroes[pos]

    def reindex(self):
        self.index = {}
        pos = 0
        while pos < len(self.heroes):
            self.index[self.heroes[pos].hid] = pos
            pos += 1

    def add(self, hero):
        if len(self.heroes) >= MAX_HEROES:
            return False
        self.heroes.append(hero)
        self.index[hero.hid] = len(self.heroes) - 1
        self.clear_formation()
        return True

    def remove(self, hid):
        pos = self.index.get(hid)
        if pos is None:
            return False
        del self.heroes[pos]
        self.reindex()
        self.clear_formation()
        return True

    def sorted_heroes(self):
        arr = []
        for hero in self.heroes:
            arr.append(hero.copy())
        arr.sort(key=lambda hero: hero.hid)
        return arr

    def role_counts(self):
        counts = [0] * len(ROLES)
        ridx = 0
        for role in ROLES:
            for hero in self.heroes:
                if hero.role == role:
                    counts[ridx] += 1
            ridx += 1
        return counts

    def snapshot(self):
        snap = []
        for hero in self.heroes:
            snap.append(hero.copy())
        return snap

    def restore(self, snap):
        self.heroes = []
        for hero in snap:
            self.heroes.append(hero.copy())
        self.reindex()
        self.clear_formation()
