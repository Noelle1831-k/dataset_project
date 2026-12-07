MAX_HEROES = 256


class Hero:
    def __init__(self, hero_id, name, power, energy):
        self.id = hero_id
        self.name = name
        self.power = power
        self.energy = energy
        self.wins = 0
        self.losses = 0
        self.score = 0
        self.streak = 0
        self.active = True

    def clone(self):
        copy = Hero(self.id, self.name, self.power, self.energy)
        copy.wins = self.wins
        copy.losses = self.losses
        copy.score = self.score
        copy.streak = self.streak
        copy.active = self.active
        return copy


class Store:
    def __init__(self):
        self.heroes = []
        self.index = {}
        self.epoch = 0

    def reset(self):
        self.heroes = []
        self.index = {}
        self.epoch += 1

    def snapshot(self):
        return [hero.clone() for hero in self.heroes]

    def restore(self, saved):
        self.heroes = [hero.clone() for hero in saved]
        self.index = {}
        for hero in self.heroes:
            self.index[hero.id] = hero
        self.epoch += 1

    def get(self, hero_id):
        return self.index.get(hero_id)

    def add(self, hero):
        if len(self.heroes) >= MAX_HEROES:
            return False
        if hero.id in self.index:
            return False
        self.heroes.append(hero)
        self.index[hero.id] = hero
        return True

    def active_heroes(self):
        return [hero for hero in self.heroes if hero.active]

    def count(self):
        return len(self.heroes)
