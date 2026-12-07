"""Domain entities, room state constants and invariant helpers."""

TIER_MIN = 1
TIER_MAX = 5
REWARD_MIN = 10
REWARD_MAX = 900
COST_MIN = 1
COST_MAX = 25

HINT_COST = 3
HINT_MAX = 5
PENALTY_STEP = 25
SOLVE_FOCUS_BONUS = 2
SOLVE_HP_PER_TIER = 2
ROOM_LIMIT = 128
JOURNAL_CAP = 128

STATE_LOCKED = "LOCKED"
STATE_OPEN = "OPEN"
STATE_SOLVED = "SOLVED"
STATES = (STATE_LOCKED, STATE_OPEN, STATE_SOLVED)

DEFAULT_MAXHP = 100
DEFAULT_FOCUS = 20


class Room:
    """A single puzzle chamber with tier, reward and hint bookkeeping."""

    def __init__(self, rid, tier, reward, cost):
        self.id = rid
        self.tier = tier
        self.reward = reward
        self.cost = cost
        self.state = STATE_LOCKED
        self.hints = 0
        self.payout = 0

    def copy(self):
        """Return an independent snapshot copy of this room."""
        clone = Room(self.id, self.tier, self.reward, self.cost)
        clone.state = self.state
        clone.hints = self.hints
        clone.payout = self.payout
        return clone

    def is_ready(self):
        """True when the room is open and can accept a solve attempt."""
        return self.state == STATE_OPEN


def payout_for(reward, hints):
    """Integer-floor payout: hints shave the reward by 25% steps."""
    return (reward * 100) // (100 + PENALTY_STEP * hints)


def make_room(rid, tier, reward, cost):
    """Build a locked room after range guards hold."""
    if not (TIER_MIN <= tier <= TIER_MAX):
        return None
    if not (REWARD_MIN <= reward <= REWARD_MAX):
        return None
    if not (COST_MIN <= cost <= COST_MAX):
        return None
    return Room(rid, tier, reward, cost)


def clamp(value, low, high):
    """Plain integer clamp used for hp and focus regains."""
    if value < low:
        return low
    if value > high:
        return high
    return value
