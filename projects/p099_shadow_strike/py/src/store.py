"""Target containers and mission state initialization."""


class Target:
    """One infiltration target with mutable assignment parameters."""

    __slots__ = ("tid", "zone", "difficulty", "value", "status", "attempts")

    def __init__(self, tid, zone, difficulty, value):
        self.tid = tid
        self.zone = zone
        self.difficulty = difficulty
        self.value = value
        self.status = 0
        self.attempts = 0


class GameState:
    """Mutable mission state plus the target index."""

    __slots__ = ("targets", "score", "alert", "turn", "combo")

    def __init__(self):
        self.targets = {}
        self.score = 0
        self.alert = 0
        self.turn = 0
        self.combo = 0

    def reset(self):
        """Return to the pristine empty mission."""
        self.targets = {}
        self.score = 0
        self.alert = 0
        self.turn = 0
        self.combo = 0


def new_state():
    """Construct an empty mission state."""
    return GameState()


def reset_state(state):
    """Clear an existing mission in place."""
    state.reset()


def find_target(state, tid):
    """Look up a target or return None."""
    return state.targets.get(tid)


def add_target(state, tid, zone, difficulty, value):
    """Insert a new active target."""
    state.targets[tid] = Target(tid, zone, difficulty, value)
    return state.targets[tid]


def remove_target(state, tid):
    """Delete a target that is known to exist."""
    del state.targets[tid]


def copy_target(target):
    """Clone a target for history snapshots."""
    clone = Target(target.tid, target.zone, target.difficulty, target.value)
    clone.status = target.status
    clone.attempts = target.attempts
    return clone


def status_name(target):
    """Return the protocol status spelling."""
    return "active" if target.status == 0 else "down"
