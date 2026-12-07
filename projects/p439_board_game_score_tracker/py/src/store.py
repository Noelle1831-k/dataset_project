"""Core session and player containers for the score tracker."""


class Player:
    """One participant with cumulative and per-turn score facts."""

    __slots__ = ("name", "total", "plays", "best", "last")

    def __init__(self, name):
        self.name = name
        self.total = 0
        self.plays = 0
        self.best = 0
        self.last = 0


class State:
    """Mutable game session, lookup index, rule configuration, and history."""

    def __init__(self):
        self.game = ""
        self.players = []
        self.index = {}
        self.initialized = False
        self.rule_enabled = False
        self.threshold = 0
        self.bonus = 0
        self.turn = 0
        self.history = []


def reset_state(state, game, names):
    """Replace a session with fresh players while preserving object identity."""
    state.game = game
    state.players = [Player(name) for name in names]
    state.index = {}
    for position, player in enumerate(state.players):
        state.index[player.name] = position
    state.initialized = True
    state.rule_enabled = False
    state.threshold = 0
    state.bonus = 0
    state.turn = 0
    state.history = []


def find_player(state, name):
    """Return the player index for a name, or -1 when it is absent."""
    position = state.index.get(name)
    if position is None:
        return -1
    return position


def total_score(state):
    """Aggregate all player totals using exact integer addition."""
    total = 0
    for player in state.players:
        total += player.total
    return total
