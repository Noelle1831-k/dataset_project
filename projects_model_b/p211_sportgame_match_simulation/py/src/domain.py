"""Domain entities, constant tables and state invariants for matches."""

SIDE_ORD = {"home": 0, "away": 1}
TYPE_ORD = {"shot": 0, "pass": 1, "press": 2, "foul": 3}
VENUES = ("HOME", "AWAY", "NEUTRAL")
WEATHERS = ("CLEAR", "RAIN", "WIND")
STAT_KEYS = (
    "goals", "shots", "ontarget", "passes", "completed",
    "presses", "turnovers", "fouls", "yellow", "red",
)


def blank_stats():
    """Fresh zeroed per-side accumulator table."""
    return {key: 0 for key in STAT_KEYS}


class Match:
    """One simulated fixture plus its journal of reversible checkpoints."""

    __slots__ = (
        "mid", "home", "away", "venue", "weather", "seed",
        "tick", "score", "stats", "events", "history", "undos",
    )

    def __init__(self, mid, home, away, venue, weather, seed):
        self.mid = mid
        self.home = home
        self.away = away
        self.venue = venue
        self.weather = weather
        self.seed = seed
        self.tick = 0
        self.score = {"home": 0, "away": 0}
        self.stats = {"home": blank_stats(), "away": blank_stats()}
        self.events = []
        self.history = []
        self.undos = 0

    def snapshot(self):
        """Deep copy of the mutable scoring state, events kept by length."""
        return {
            "tick": self.tick,
            "score": {"home": self.score["home"], "away": self.score["away"]},
            "stats": {
                "home": dict(self.stats["home"]),
                "away": dict(self.stats["away"]),
            },
            "events": len(self.events),
        }

    def restore(self, snap):
        """Reinstate a checkpoint and discard newer simulated events."""
        self.tick = snap["tick"]
        self.score = dict(snap["score"])
        self.stats = {
            "home": dict(snap["stats"]["home"]),
            "away": dict(snap["stats"]["away"]),
        }
        self.events = self.events[:snap["events"]]
        self.undos += 1


def opposing(side):
    """Return the mirror side token."""
    return "away" if side == "home" else "home"


def total(match, side, key):
    """Read one accumulator without exposing the backing table."""
    return match.stats[side][key]


def points(match, side):
    """Match points equal goals scored in this simulation."""
    return match.score[side]


def valid_venue(value):
    return value in VENUES


def valid_weather(value):
    return value in WEATHERS
