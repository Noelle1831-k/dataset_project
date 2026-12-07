from parser import terrain_mul

MAX_TERRITORIES = 256


def make_record(owner, terrain, troops, gold, turn):
    rec = {
        "owner": owner,
        "terrain": terrain,
        "troops": troops,
        "gold": gold,
        "power": 0,
        "turn": turn,
    }
    rec["power"] = compute_power(rec)
    return rec


def compute_power(rec):
    mul = terrain_mul(rec["terrain"])
    if mul < 0:
        mul = 100
    return (rec["troops"] * mul) // 100


def copy_record(rec):
    return {
        "owner": rec["owner"],
        "terrain": rec["terrain"],
        "troops": rec["troops"],
        "gold": rec["gold"],
        "power": rec["power"],
        "turn": rec["turn"],
    }


class World:
    def __init__(self):
        self.items = {}
        self.turn = 0

    def reset(self):
        self.items = {}
        self.turn = 0

    def get(self, tid):
        if tid not in self.items:
            return None
        return self.items[tid]

    def put(self, tid, rec):
        self.items[tid] = rec

    def drop(self, tid):
        if tid in self.items:
            del self.items[tid]

    def count(self):
        return len(self.items)

    def snapshot(self):
        snap = {}
        for tid in self.items:
            snap[tid] = copy_record(self.items[tid])
        return snap

    def restore(self, snap):
        self.items = {}
        for tid in snap:
            self.items[tid] = copy_record(snap[tid])

    def ids(self):
        out = []
        for tid in self.items:
            out.append(tid)
        out.sort()
        return out

    def owners(self):
        seen = {}
        out = []
        for tid in self.items:
            owner = self.items[tid]["owner"]
            if owner not in seen:
                seen[owner] = True
                out.append(owner)
        out.sort()
        return out
