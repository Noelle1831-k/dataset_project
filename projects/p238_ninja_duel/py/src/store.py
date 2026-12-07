MAX_HP = 100
MAX_STAMINA = 60
MAX_ATK = 50
MAX_NINJAS = 64
MAX_DUELS = 8
GRID = 9
HISTORY_DEPTH = 128
STANCE_BONUS = {"wind": 1, "water": 0, "fire": 3, "shadow": 2}
STANCE_SCORE = {"wind": 20, "water": 10, "fire": 30, "shadow": 25}


class Ninja:
    def __init__(self, nid, duel, hp, stamina, atk, stance, seq):
        self.nid = nid
        self.duel = duel
        self.hp = hp
        self.stamina = stamina
        self.atk = atk
        self.stance = stance
        self.seq = seq
        self.x = 4
        self.y = 4

    def copy(self):
        other = Ninja(self.nid, self.duel, self.hp, self.stamina,
                      self.atk, self.stance, self.seq)
        other.x = self.x
        other.y = self.y
        return other


class Store:
    def __init__(self):
        self.duels = 0
        self.ninjas = {}
        self.seq = 1
        self.strikes = 0
        self.dmg_sum = 0

    def clear_all(self):
        self.duels = 0
        self.ninjas = {}
        self.seq = 1
        self.strikes = 0
        self.dmg_sum = 0

    def init_duels(self, count):
        self.duels = count
        self.ninjas = {}
        self.seq = 1
        self.strikes = 0
        self.dmg_sum = 0

    def find(self, nid):
        return self.ninjas.get(nid)

    def add(self, ninja):
        self.ninjas[ninja.nid] = ninja
        self.seq += 1
        return ninja

    def remove_all(self):
        self.ninjas = {}

    def snapshot(self):
        snap = {}
        for nid in self.ninjas:
            snap[nid] = self.ninjas[nid].copy()
        return {
            "ninjas": snap,
            "seq": self.seq,
            "strikes": self.strikes,
            "dmg_sum": self.dmg_sum,
            "duels": self.duels,
        }

    def restore(self, snap):
        self.ninjas = snap["ninjas"]
        self.seq = snap["seq"]
        self.strikes = snap["strikes"]
        self.dmg_sum = snap["dmg_sum"]
        self.duels = snap["duels"]

    def count(self):
        return len(self.ninjas)
