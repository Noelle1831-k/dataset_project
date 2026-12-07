"""Unit registry container: builtin seeding, lookup and ordered iteration."""

from parser import DIMS

BUILTINS = [
    ("metre", "length", 10000, 0),
    ("kilometre", "length", 10000000, 0),
    ("centimetre", "length", 100, 0),
    ("inch", "length", 2540, 0),
    ("foot", "length", 3048, 0),
    ("gram", "mass", 10000, 0),
    ("kilogram", "mass", 10000000, 0),
    ("pound", "mass", 45360, 0),
    ("litre", "volume", 10000, 0),
    ("gallon", "volume", 37850, 0),
    ("celsius", "temp", 10000, 0),
    ("fahrenheit", "temp", 5556, 0),
    ("second", "time", 10000, 0),
    ("minute", "time", 600000, 0),
    ("hour", "time", 36000000, 0),
]


class Store:
    def __init__(self):
        self.units = {}
        self.order = []
        self.seed()

    def seed(self):
        for name, dim, factor, offset in BUILTINS:
            self.units[name] = {
                "name": name,
                "dim": dim,
                "factor": factor,
                "offset": offset,
                "builtin": True,
            }
            self.order.append(name)

    def get(self, name):
        return self.units.get(name)

    def exists(self, name):
        return name in self.units

    def is_builtin(self, name):
        rec = self.units.get(name)
        if rec is None:
            return False
        return rec["builtin"]

    def insert(self, name, dim, factor, offset, builtin=False):
        self.units[name] = {
            "name": name,
            "dim": dim,
            "factor": factor,
            "offset": offset,
            "builtin": builtin,
        }
        self.order.append(name)

    def delete(self, name):
        rec = self.units.pop(name, None)
        if rec is None:
            return None
        kept = []
        for item in self.order:
            if item != name:
                kept.append(item)
        self.order = kept
        return rec

    def all_units(self):
        result = []
        for name in self.order:
            rec = self.units.get(name)
            if rec is not None:
                result.append(rec)
        return result

    def dim_units(self, dim):
        result = []
        for rec in self.all_units():
            if rec["dim"] == dim:
                result.append(rec)
        return result

    def dim_count(self):
        seen = {}
        total = 0
        for rec in self.all_units():
            if rec["dim"] not in seen:
                seen[rec["dim"]] = True
                total += 1
        return total
