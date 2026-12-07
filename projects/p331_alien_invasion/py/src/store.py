"""Core alien containers and state initialization."""


class Alien:
    __slots__ = ("ident", "lane", "distance", "hp", "threat", "speed")

    def __init__(self, ident, lane, distance, hp, threat, speed):
        self.ident = ident
        self.lane = lane
        self.distance = distance
        self.hp = hp
        self.threat = threat
        self.speed = speed


class Game:
    def __init__(self):
        self.initialized = False
        self.base = 100
        self.energy = 0
        self.ammo = 0
        self.capacity = 0
        self.aliens = []
        self.kills = 0
        self.breaches = 0
        self.score = 0
        self.over = False

    def reset(self, energy, ammo, capacity):
        self.initialized = True
        self.base = 100
        self.energy = energy
        self.ammo = ammo
        self.capacity = capacity
        self.aliens = []
        self.kills = 0
        self.breaches = 0
        self.score = 0
        self.over = False

    def find(self, ident):
        for alien in self.aliens:
            if alien.ident == ident:
                return alien
        return None

    def add(self, alien):
        self.aliens.append(alien)

    def remove(self, ident):
        for index in range(len(self.aliens)):
            if self.aliens[index].ident == ident:
                del self.aliens[index]
                return True
        return False


def copy_alien(alien):
    return Alien(alien.ident, alien.lane, alien.distance,
                 alien.hp, alien.threat, alien.speed)


def clone_aliens(aliens):
    return [copy_alien(alien) for alien in aliens]


def active_count(game):
    return len(game.aliens)


def find_lane(game, lane):
    return [alien for alien in game.aliens if alien.lane == lane]
