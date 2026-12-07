MAX_PLAYS = 10000
MAX_TARGET = 1000000
MAX_TURNS = 100000
MAX_POINTS = 100000
MAX_RISK = 1000


def make_play(pid, name, points, risk, turn):
    return {
        "id": pid,
        "name": name,
        "points": points,
        "risk": risk,
        "turn": turn,
    }


def copy_play(play):
    return make_play(play["id"], play["name"], play["points"],
                     play["risk"], play["turn"])


class Store:
    """Session container: game profile plus the live play ordering."""

    def __init__(self):
        self.reset()

    def reset(self):
        self.active = False
        self.name = ""
        self.target = 0
        self.max_turns = 0
        self.plays = []
        self.turn_seq = 0

    def init(self, name, target, max_turns):
        if self.active:
            return False
        self.active = True
        self.name = name
        self.target = target
        self.max_turns = max_turns
        self.plays = []
        self.turn_seq = 0
        return True

    def count(self):
        return len(self.plays)

    def free_slots(self):
        return MAX_PLAYS - len(self.plays)

    def at_capacity(self):
        return len(self.plays) >= MAX_PLAYS

    def index_of(self, pid):
        idx = 0
        for play in self.plays:
            if play["id"] == pid:
                return idx
            idx += 1
        return -1

    def has(self, pid):
        return self.index_of(pid) >= 0

    def next_turn(self):
        self.turn_seq += 1
        return self.turn_seq

    def insert(self, play):
        """Keep creation/turn order; turn is unique so this is total."""
        pos = len(self.plays)
        for idx in range(len(self.plays)):
            if self.plays[idx]["turn"] > play["turn"]:
                pos = idx
                break
        self.plays.insert(pos, play)
        return pos

    def remove_at(self, idx):
        del self.plays[idx]

    def sorted_by_id(self):
        return sorted(self.plays, key=lambda p: p["id"])

    def total_points(self):
        total = 0
        for play in self.plays:
            total += play["points"]
        return total

    def total_risk(self):
        total = 0
        for play in self.plays:
            total += play["risk"]
        return total
