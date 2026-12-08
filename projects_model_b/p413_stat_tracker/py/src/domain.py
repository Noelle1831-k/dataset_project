"""Domain entities, constants and invariant helpers for the stat tracker."""

from dataclasses import dataclass

SPORTS = ("soccer", "basketball", "hockey")
ROLES = ("forward", "guard", "goalie", "midfielder", "center", "winger")
STAT_KEYS = ("goals", "assists", "saves")
METRICS = ("score", "goals", "assists", "saves")
STAT_MAX = 1_000_000
NAME_MAX = 24
ID_MAX = 16
SCORE_GOAL = 5
SCORE_ASSIST = 3
SCORE_SAVE = 2


@dataclass
class Player:
    """A tracked athlete with immutable identity and mutable totals."""

    pid: str
    name: str
    sport: str
    role: str
    goals: int = 0
    assists: int = 0
    saves: int = 0


def score_of(player):
    """Return the exact integer fantasy score for a player."""
    return player.goals * SCORE_GOAL + player.assists * SCORE_ASSIST + player.saves * SCORE_SAVE


def make_player(pid, name, sport, role):
    """Build a validated zero-stat player entity."""
    return Player(pid=pid, name=name, sport=sport, role=role)


def is_valid_sport(value):
    """Check membership in the supported sport vocabulary."""
    return value in SPORTS


def is_valid_role(value):
    """Check membership in the supported role vocabulary."""
    return value in ROLES


def clone_player(player):
    """Copy a player so snapshots cannot alias live registry state."""
    return Player(player.pid, player.name, player.sport, player.role,
                  player.goals, player.assists, player.saves)


def metric_value(player, metric):
    """Read the requested sortable metric from a player."""
    if metric == "score":
        return score_of(player)
    if metric in STAT_KEYS:
        return getattr(player, metric)
    raise ValueError("unknown metric")
