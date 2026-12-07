"""Entity containers, rifle table and state initialization."""

MAX_CAP = 200
MAX_TARGETS = 1000000

RIFLES = (
    ("M40", 72, 38, 700),
    ("AWM", 88, 62, 1300),
    ("SR25", 61, 29, 550),
    ("TAC50", 80, 75, 1600),
)


def rifle_index(name):
    idx = 0
    while idx < len(RIFLES):
        if RIFLES[idx][0] == name:
            return idx
        idx += 1
    return -1


def make_target(tid, name, dist, priority, hp):
    return {
        "id": tid,
        "name": name,
        "dist": dist,
        "priority": priority,
        "hp": hp,
        "max_hp": hp,
        "shots": 0,
        "hits": 0,
        "score": 0,
    }


class Game:
    def __init__(self):
        self.reset()

    def reset(self):
        self.ready = False
        self.mission = ""
        self.capacity = 0
        self.base_xp = 0
        self.targets = []
        self.by_id = {}
        self.shots = 0
        self.hits = 0
        self.score = 0
        self.history = []

    def is_full(self):
        return len(self.targets) >= self.capacity

    def find(self, tid):
        return self.by_id.get(tid)

    def add(self, target):
        self.targets.append(target)
        self.by_id[target["id"]] = target

    def remove(self, tid):
        target = self.by_id.pop(tid, None)
        if target is None:
            return False
        keep = []
        for item in self.targets:
            if item["id"] != tid:
                keep.append(item)
        self.targets = keep
        return True

    def alive(self):
        count = 0
        for item in self.targets:
            if item["hp"] > 0:
                count += 1
        return count

    def killed(self):
        return len(self.targets) - self.alive()
