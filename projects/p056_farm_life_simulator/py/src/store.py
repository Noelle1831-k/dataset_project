CROP_COST = (2, 3, 5)
CROP_GROW = (3, 4, 5)
CROP_YIELD = (4, 5, 8)
ANIMAL_COST = (8, 20, 15)
ANIMAL_MATURE = (2, 3, 4)
ANIMAL_INTERVAL = (2, 3, 4)
ANIMAL_RATE = (1, 2, 1)
ANIMAL_PRODUCT = (3, 4, 5)
MAX_CROPS = 200
MAX_ANIMALS = 100
MAX_ENERGY = 200


class Farm:
    def __init__(self, cash, energy, season):
        self.cash = cash
        self.energy = energy
        self.day = 0
        self.season = season
        self.xp = 0
        self.crops = []
        self.animals = []
        self.stock = [0, 0, 0, 0, 0, 0]
        self.next_crop_id = 1
        self.next_animal_id = 1
        self.total_harvested = 0
        self.total_sold = 0
        self.total_earned = 0

    def snapshot(self):
        return {
            "cash": self.cash,
            "energy": self.energy,
            "day": self.day,
            "season": self.season,
            "xp": self.xp,
            "crops": [dict(item) for item in self.crops],
            "animals": [dict(item) for item in self.animals],
            "stock": list(self.stock),
            "next_crop_id": self.next_crop_id,
            "next_animal_id": self.next_animal_id,
            "total_harvested": self.total_harvested,
            "total_sold": self.total_sold,
            "total_earned": self.total_earned,
        }

    def restore(self, state):
        self.cash = state["cash"]
        self.energy = state["energy"]
        self.day = state["day"]
        self.season = state["season"]
        self.xp = state["xp"]
        self.crops = [dict(item) for item in state["crops"]]
        self.animals = [dict(item) for item in state["animals"]]
        self.stock = list(state["stock"])
        self.next_crop_id = state["next_crop_id"]
        self.next_animal_id = state["next_animal_id"]
        self.total_harvested = state["total_harvested"]
        self.total_sold = state["total_sold"]
        self.total_earned = state["total_earned"]

    def crop_capacity(self):
        return len(self.crops) < MAX_CROPS

    def animal_capacity(self):
        return len(self.animals) < MAX_ANIMALS

    def level(self):
        return 1 + self.xp // 50
