"""Core roster containers and town state."""


class Fighter:
    def __init__(self, ident, role, hp, ammo, power):
        self.id = ident
        self.role = role
        self.hp = hp
        self.ammo = ammo
        self.power = power
        self.score = 0

    def row(self):
        return (self.id, self.role, self.score, self.hp, self.ammo, self.power)


class Game:
    def __init__(self):
        self.reset(0, "")

    def reset(self, capacity, mode):
        self.active = capacity > 0
        self.capacity = capacity
        self.mode = mode
        self.fighters = []
        self.shots = 0
        self.hits = 0
        self.misses = 0
        self.kills = 0
        self.civilian_hits = 0

    def find(self, ident):
        for fighter in self.fighters:
            if fighter.id == ident:
                return fighter
        return None

    def insert(self, fighter):
        if not self.active or len(self.fighters) >= self.capacity:
            return False
        self.fighters.append(fighter)
        return True

    def remove(self, ident):
        for index in range(len(self.fighters)):
            if self.fighters[index].id == ident:
                del self.fighters[index]
                return True
        return False

    def count(self):
        return len(self.fighters)

    def role_count(self, role):
        total = 0
        for fighter in self.fighters:
            if fighter.role == role:
                total += 1
        return total
