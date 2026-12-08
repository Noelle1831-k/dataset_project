"""Challenge entities, enums and invariant checks."""
from dataclasses import dataclass

DIFFICULTIES = ("easy", "normal", "hard")
STATUSES = ("active", "completed", "failed")
WEIGHTS = {"easy": 1, "normal": 2, "hard": 3}
INIT_KEYS = ("id", "difficulty", "size", "energy", "limit", "target")

@dataclass
class Challenge:
    cid: str
    difficulty: str
    size: int
    energy: int
    initial_energy: int
    limit: int
    target: int
    score: int = 0
    moves: int = 0
    status: str = "active"

    def weight(self):
        return WEIGHTS[self.difficulty]

    def weighted(self):
        return self.score * self.weight()

    def progress(self):
        value = self.score * 10000 // self.target
        return min(value, 10000)

    def snapshot(self):
        return {"score": self.score, "moves": self.moves,
                "energy": self.energy, "status": self.status}

    def restore(self, snap):
        self.score = snap["score"]
        self.moves = snap["moves"]
        self.energy = snap["energy"]
        self.status = snap["status"]

def build_challenge(values):
    cid, difficulty, size, energy, limit, target = values
    if not cid or difficulty not in DIFFICULTIES:
        return None
    if size < 4 or size > 12 or energy < 0 or energy > 100:
        return None
    if limit < 1 or limit > 200 or target < 1 or target > 10000:
        return None
    return Challenge(cid, difficulty, size, energy, energy, limit, target)

def stars_for(challenge):
    if challenge.status != "completed":
        return 0
    if challenge.moves <= challenge.limit // 2 and challenge.energy >= challenge.initial_energy // 2:
        return 3
    if challenge.moves <= challenge.limit:
        return 2
    return 1

def is_finished(challenge):
    return challenge.status != "active"
