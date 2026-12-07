"""Entity containers, lookup, capacity rules and full-state snapshots."""

MAX_PETS = 100
MAX_HISTORY = 100


class Pet:
    __slots__ = ("pet_id", "species", "power", "speed", "wisdom",
                 "fly", "race", "battle", "energy", "wins", "losses")

    def __init__(self, pet_id, species, power, speed, wisdom):
        self.pet_id = pet_id
        self.species = species
        self.power = power
        self.speed = speed
        self.wisdom = wisdom
        self.fly = 0
        self.race = 0
        self.battle = 0
        self.energy = 100
        self.wins = 0
        self.losses = 0

    def state(self):
        return {
            "pet_id": self.pet_id, "species": self.species, "power": self.power,
            "speed": self.speed, "wisdom": self.wisdom, "fly": self.fly,
            "race": self.race, "battle": self.battle, "energy": self.energy,
            "wins": self.wins, "losses": self.losses,
        }


class Game:
    def __init__(self):
        self.pets = {}
        self.history = []

    def size(self):
        return len(self.pets)

    def has_room(self):
        return len(self.pets) < MAX_PETS

    def find(self, pet_id):
        return self.pets.get(pet_id)

    def insert(self, pet):
        self.pets[pet.pet_id] = pet

    def all_pets(self):
        return list(self.pets.values())

    def snapshot(self):
        return [pet.state() for pet in self.pets.values()]

    def restore(self, snapshot):
        rebuilt = {}
        for saved in snapshot:
            pet = Pet(saved["pet_id"], saved["species"], saved["power"],
                      saved["speed"], saved["wisdom"])
            pet.fly = saved["fly"]
            pet.race = saved["race"]
            pet.battle = saved["battle"]
            pet.energy = saved["energy"]
            pet.wins = saved["wins"]
            pet.losses = saved["losses"]
            rebuilt[pet.pet_id] = pet
        self.pets = rebuilt
