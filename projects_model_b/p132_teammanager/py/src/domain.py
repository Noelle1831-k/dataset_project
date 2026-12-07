"""Domain entities, constants and invariant checks for TeamManager."""

from dataclasses import dataclass

ROLES = ("GK", "DEF", "MID", "FWD")
TACTICS = ("ATTACK", "BALANCED", "DEFEND")
SORTS = ("id", "rating", "wage", "form")
ORDERS = ("asc", "desc")
SCOPES = ("summary", "squad", "leaders")


class DomainIssue(Exception):
    """Carries a protocol error code up to the router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Player:
    player_id: str
    role: str
    rating: int
    wage: int
    form: int
    trainings: int = 0

    def clone(self):
        return Player(self.player_id, self.role, self.rating,
                      self.wage, self.form, self.trainings)


class GameState:
    """Mutable club state; snapshots clone the roster and counters."""

    def __init__(self):
        self.initialized = False
        self.budget = 0
        self.wage_cap = 0
        self.players = {}
        self.tick = 0
        self.points = 0
        self.wins = 0
        self.draws = 0
        self.losses = 0

    def reset(self, budget, wage_cap):
        self.initialized = True
        self.budget = budget
        self.wage_cap = wage_cap
        self.players = {}
        self.tick = 0
        self.points = 0
        self.wins = 0
        self.draws = 0
        self.losses = 0

    def clone(self):
        other = GameState()
        other.initialized = self.initialized
        other.budget = self.budget
        other.wage_cap = self.wage_cap
        other.players = {key: value.clone() for key, value in self.players.items()}
        other.tick = self.tick
        other.points = self.points
        other.wins = self.wins
        other.draws = self.draws
        other.losses = self.losses
        return other


def require_range(value, low, high):
    if value is None or value < low or value > high:
        raise DomainIssue("BAD_ARG")
    return value


def require_choice(value, choices):
    if value is None:
        raise DomainIssue("BAD_ARG")
    chosen = value.upper()
    if chosen not in choices:
        raise DomainIssue("BAD_ARG")
    return chosen


def make_player(player_id, role, rating, wage, form):
    """Build a fully validated player record."""
    if not player_id or len(player_id) > 16:
        raise DomainIssue("BAD_ARG")
    return Player(player_id, role, rating, wage, form, 0)


def match_outcome(margin):
    """Map a tactical margin to result, reward and league points."""
    if margin >= 8:
        return "WIN", 3000, 3
    if margin >= -8:
        return "DRAW", 1000, 1
    return "LOSS", 0, 0
