"""Indexed hunter and monster repository with aggregate accessors."""
from domain import monster_catalog


class Repository:
    """Owns all mutable guild entities and provides lookup helpers."""

    def __init__(self):
        self.monsters = {monster["id"]: monster for monster in monster_catalog()}
        self.hunters = {}

    def add_hunter(self, hunter):
        """Insert a new hunter; callers check duplicates first."""
        self.hunters[hunter["id"]] = hunter
        return hunter

    def has_hunter(self, hunter_id):
        return hunter_id in self.hunters

    def get_hunter(self, hunter_id):
        return self.hunters.get(hunter_id)

    def get_monster(self, monster_id):
        return self.monsters.get(monster_id)

    def all_hunters(self):
        return list(self.hunters.values())

    def all_monsters(self):
        return list(self.monsters.values())

    def hunter_count(self):
        return len(self.hunters)

    def total_score(self):
        """Sum hunter scores using a plain integer accumulator."""
        total = 0
        for hunter in self.hunters.values():
            total += hunter["score"]
        return total

    def total_hunts(self):
        total = 0
        for hunter in self.hunters.values():
            total += hunter["hunts"]
        return total
