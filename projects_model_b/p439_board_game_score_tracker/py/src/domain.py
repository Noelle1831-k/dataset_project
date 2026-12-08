"""Board-game player entity, scoring constants and invariant checks."""

MIN_SCORE = 0
MAX_SCORE = 9999
MAX_DELTA = 500
ALERT_SCORE = 1000
OUTLIER_DELTA = 25
MIN_ID = 1
MAX_ID = 999999


class Player:
    """Mutable scoreboard row keyed by a stable integer id."""

    __slots__ = ("pid", "name", "game", "score", "plays")

    def __init__(self, pid, name, game):
        self.pid = pid
        self.name = name
        self.game = game
        self.score = 0
        self.plays = 0

    def state(self):
        """Immutable snapshot used by the journal."""
        return (self.score, self.plays)

    def restore(self, state):
        """Roll one row back to a previously captured snapshot."""
        self.score = state[0]
        self.plays = state[1]
        return self

    def valid(self):
        """Check every stored invariant before the row is published."""
        if self.pid < MIN_ID or self.pid > MAX_ID:
            return False
        if not self.name or not self.game:
            return False
        if self.score < MIN_SCORE or self.score > MAX_SCORE:
            return False
        return self.plays >= 0


def make_player(pid, name, game):
    """Build a freshly registered player at zero score."""
    player = Player(pid, name, game)
    player.score = MIN_SCORE
    player.plays = 0
    return player


def clamp_score(value):
    """Clamp an unbounded candidate score into the legal band."""
    if value < MIN_SCORE:
        return MIN_SCORE
    if value > MAX_SCORE:
        return MAX_SCORE
    return value


def apply_delta(player, delta):
    """Apply one scored turn; report clamping and first threshold crossing."""
    before = player.score
    raw = before + delta
    after = clamp_score(raw)
    clamped = 1 if after != raw else 0
    player.score = after
    player.plays += 1
    alert = 1 if (before < ALERT_SCORE <= after) else 0
    return clamped, alert


def delta_bounds():
    """Return the closed delta window accepted by UPDATE."""
    return (-MAX_DELTA, MAX_DELTA)
