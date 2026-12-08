"""Sports score entities, constants and domain invariant checks."""

from dataclasses import dataclass

from lexer import is_team_token

MAX_TEAMS = 64
MAX_SCORE = 1000000
MAX_TICKS = 1000000
MAX_DELTA = 1000
MAX_TICK_STEP = 1000
MAX_STEPS = 100
MAX_JOURNAL = 1024
STATUS_ACTIVE = "ACTIVE"


@dataclass
class Team:
    """Mutable scoreboard row with cumulative playing time."""
    team: str
    score: int = 0
    ticks: int = 0
    updates: int = 0
    status: str = STATUS_ACTIVE


def make_team(team_id):
    """Build a fresh team after validating its identifier."""
    if not is_team_token(team_id):
        return None
    return Team(team=team_id)


def apply_update(team, delta, ticks):
    """Apply a correction and tick increment, returning None or a code."""
    if delta < -MAX_DELTA or delta > MAX_DELTA:
        return "DOMAIN"
    if ticks < 0 or ticks > MAX_TICK_STEP:
        return "DOMAIN"
    new_score = team.score + delta
    new_ticks = team.ticks + ticks
    if new_score < 0 or new_score > MAX_SCORE:
        return "DOMAIN"
    if new_ticks < 0 or new_ticks > MAX_TICKS:
        return "DOMAIN"
    team.score = new_score
    team.ticks = new_ticks
    team.updates += 1
    return None
