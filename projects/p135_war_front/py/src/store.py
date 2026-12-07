"""World container: sectors, resource pools, lookup and snapshot support."""

SECTOR_COUNT = 5
MAX_HISTORY = 200
MAX_GOLD = 1000000
MAX_SUPPLY = 1000000
MAX_ENEMY = 999
INITIAL_ENEMY = [40, 60, 80, 100, 120]


class World:
    def __init__(self):
        self.initialized = False
        self.gold = 0
        self.supply = 0
        self.turn = 0
        self.turn_limit = 1
        self.reserve = 0
        self.history = []
        self.sectors = []

    def reset(self, gold, supply, turn_limit):
        self.initialized = True
        self.gold = gold
        self.supply = supply
        self.turn = 0
        self.turn_limit = turn_limit
        self.reserve = 0
        self.history = []
        self.sectors = []
        for idx in range(SECTOR_COUNT):
            self.sectors.append({
                "id": idx + 1,
                "enemy": INITIAL_ENEMY[idx],
                "own": 0,
            })

    def sector(self, sid):
        if sid < 1 or sid > SECTOR_COUNT:
            return None
        return self.sectors[sid - 1]

    def total_own(self):
        total = 0
        for sec in self.sectors:
            total += sec["own"]
        return total

    def total_enemy(self):
        total = 0
        for sec in self.sectors:
            total += sec["enemy"]
        return total

    def controlled_count(self):
        count = 0
        for sec in self.sectors:
            if sec["own"] > 0 and sec["enemy"] == 0:
                count += 1
        return count

    def occupied_count(self):
        count = 0
        for sec in self.sectors:
            if sec["own"] > 0:
                count += 1
        return count



def make_world():
    return World()


def status_of(sec):
    if sec["own"] > 0 and sec["enemy"] == 0:
        return "HELD"
    if sec["own"] > 0:
        return "CONTESTED"
    if sec["enemy"] > 0:
        return "ENEMY"
    return "EMPTY"


def power_of(sec):
    return sec["own"] * 2 - sec["enemy"]


def threat_of(sec):
    return sec["enemy"] - sec["own"] * 2
