"""Board-game player entity, invariants and deterministic coaching policy."""

from dataclasses import dataclass, replace

ROLE_BONUS = {1: 7, 2: 12, 3: 5, 4: 9}
ROLE_NAME = {1: "DIPLOMAT", 2: "BUILDER", 3: "RAIDER", 4: "SCOUT"}
MIN_POS, MAX_POS = 0, 23
MIN_RES, MAX_RES = 0, 1000
MIN_GOAL, MAX_GOAL = 0, 100
CAPACITY = 12


@dataclass(frozen=True)
class Player:
    ident: str
    role: int
    pos: int
    res: int
    goal: int


def make_player(ident, role, pos, res, goal):
    """Build a player after validating every invariant."""
    if role not in ROLE_BONUS or not MIN_POS <= pos <= MAX_POS:
        return None
    if not MIN_RES <= res <= MAX_RES or not MIN_GOAL <= goal <= MAX_GOAL:
        return None
    return Player(ident, role, pos, res, goal)


def score_player(player, target):
    """Compute the bounded integer coaching score."""
    bonus = ROLE_BONUS[player.role]
    raw = player.pos * 11 + player.res * 2 + player.goal * 37 + bonus
    if player.goal >= target:
        raw += 100
    return min(9999, raw)


def status_of(player, target):
    """Classify the player's game phase."""
    if player.goal >= target:
        return "WINNING"
    if player.pos >= 18 and player.res >= 250:
        return "PRESSURE"
    if player.pos >= 12:
        return "MIDGAME"
    return "OPENING"


def advise(player, target):
    """Return the deterministic action and its compact reason."""
    if player.goal >= target:
        return "HOLD", "GOAL_MET"
    if player.res >= 250:
        return "BUILD", "RESERVE_READY"
    if player.pos % 3 == 0:
        return "SCOUT", "SCOUT_ROUTE"
    return "ADVANCE", "ADVANCE_LINE"


def changed(player, pos=None, res=None, goal=None):
    """Return a copy with only the supplied numeric fields replaced."""
    return replace(player, pos=player.pos if pos is None else pos,
                   res=player.res if res is None else res,
                   goal=player.goal if goal is None else goal)
