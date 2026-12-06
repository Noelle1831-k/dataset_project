"""Quest records, score rules, and the in-memory roster container."""

from parser import in_param_range

MAX_QUESTS = 256


class Quest:
    """A mutable quest row; history stores detached copies."""

    __slots__ = ("qid", "enemy", "skill", "time")

    def __init__(self, qid, enemy, skill, time):
        self.qid = qid
        self.enemy = enemy
        self.skill = skill
        self.time = time

    def clone(self):
        return Quest(self.qid, self.enemy, self.skill, self.time)


def quest_score(quest):
    """Compute the exact non-negative integer difficulty score."""
    pressure = 300 - quest.time
    if pressure < 0:
        pressure = 0
    return quest.enemy * 4 + quest.skill * 3 + pressure


def quest_grade(score):
    """Map an integer score to its deterministic letter grade."""
    if score >= 850:
        return "S"
    if score >= 700:
        return "A"
    if score >= 550:
        return "B"
    if score >= 400:
        return "C"
    return "D"


def valid_values(enemy, skill, time):
    return in_param_range(enemy, skill, time)


class Roster:
    """Dictionary-backed entity store with a fixed capacity."""

    def __init__(self):
        self.items = {}

    def clear(self):
        self.items = {}

    def size(self):
        return len(self.items)

    def full(self):
        return len(self.items) >= MAX_QUESTS

    def find(self, qid):
        return self.items.get(qid)

    def insert(self, quest):
        self.items[quest.qid] = quest

    def erase(self, qid):
        if qid in self.items:
            del self.items[qid]

    def snapshot(self):
        return sorted(self.items.values(), key=lambda quest: quest.qid)
