"""Roster entities and the indexed battle state container."""

MAX_CHARS = 64


class Character:
    __slots__ = ("ident", "team", "hp", "atk", "deff", "spd")

    def __init__(self, ident, team, hp, atk, deff, spd):
        self.ident = ident
        self.team = team
        self.hp = hp
        self.atk = atk
        self.deff = deff
        self.spd = spd

    def power(self):
        return self.hp * 2 + self.atk * 3 + self.deff * 2 + self.spd * 4

    def clone(self):
        return Character(self.ident, self.team, self.hp, self.atk, self.deff, self.spd)

    def alive(self):
        return self.hp > 0


class Battle:
    def __init__(self):
        self.chars = []
        self.turn = 0

    def find(self, ident):
        for index, unit in enumerate(self.chars):
            if unit.ident == ident:
                return index
        return -1

    def insert(self, unit):
        self.chars.append(unit)

    def remove_at(self, index):
        self.chars.pop(index)

    def clone(self):
        copy = Battle()
        copy.chars = [unit.clone() for unit in self.chars]
        copy.turn = self.turn
        return copy

    def restore(self, snapshot):
        self.chars = [unit.clone() for unit in snapshot.chars]
        self.turn = snapshot.turn

    def living(self, team=None):
        result = []
        for unit in self.chars:
            if unit.hp > 0 and (team is None or unit.team == team):
                result.append(unit)
        return result
