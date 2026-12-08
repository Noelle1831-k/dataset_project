"""Domain entities, encounter kind constants and invariant helpers."""

TRAP = "TRAP"
PUZZLE = "PUZZLE"
MONSTER = "MONSTER"
KINDS = (TRAP, PUZZLE, MONSTER)

JOURNAL_LIMIT = 32
BALANCE_LOW = 3500
BALANCE_HIGH = 6500
ALERT_THREAT = 60


def is_kind(kind):
    """True when the token names a supported encounter kind."""
    return kind in KINDS


class Encounter:
    """A trap, puzzle or monster placed in one room slot."""

    def __init__(self, kind, threat, reward):
        self.kind = kind
        self.threat = threat
        self.reward = reward

    def effective_threat(self):
        """Kind-adjusted hazard consumed by the delve simulator."""
        if self.kind == TRAP:
            return self.threat + 10
        if self.kind == PUZZLE:
            return self.threat - 5 if self.threat > 5 else 0
        return self.threat + 5


class Dungeon:
    """Dungeon blueprint plus its accumulated run summary."""

    def __init__(self, ident, depth, gold):
        self.ident = ident
        self.depth = depth
        self.gold = gold
        self.rooms = [None] * depth
        self.runs = 0
        self.last_score = 0
        self.last_outcome = ""
        self.total_cleared = 0

    def filled_count(self):
        """Number of occupied room slots."""
        total = 0
        for room in self.rooms:
            if room is not None:
                total += 1
        return total

    def snapshot(self):
        """Mutable-state copy handed to the journal for rollback."""
        return {
            "rooms": list(self.rooms),
            "runs": self.runs,
            "last_score": self.last_score,
            "last_outcome": self.last_outcome,
            "total_cleared": self.total_cleared,
        }

    def restore(self, snap):
        """Reinstate a previously captured snapshot."""
        self.rooms = list(snap["rooms"])
        self.runs = snap["runs"]
        self.last_score = snap["last_score"]
        self.last_outcome = snap["last_outcome"]
        self.total_cleared = snap["total_cleared"]
