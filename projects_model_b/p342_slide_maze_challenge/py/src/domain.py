"""Domain entities, maze invariants, and run-state snapshots."""
from dataclasses import dataclass, field

ACTIVE = "ACTIVE"
CLEARED = "CLEARED"
TRAPPED = "TRAPPED"
STATUSES = (ACTIVE, CLEARED, TRAPPED)
DIRECTIONS = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}


class DomainError(Exception):
    """Raised when a well-formed command violates maze invariants."""

    def __init__(self, detail=""):
        super().__init__(detail or "domain")
        self.code = "DOMAIN"


@dataclass(frozen=True)
class Level:
    """Immutable maze geometry and feature placement."""

    level_id: str
    width: int
    height: int
    start: tuple
    exit: tuple
    walls: frozenset
    traps: frozenset
    stars: frozenset

    def inside(self, pos):
        """Return whether a coordinate is on the board."""
        return 0 <= pos[0] < self.width and 0 <= pos[1] < self.height

    def star_count(self):
        """Count the level's collectible stars."""
        return len(self.stars)


@dataclass
class RunState:
    """Mutable state for one attempt on a level."""

    level: Level
    run_id: int
    pos: tuple
    status: str = ACTIVE
    ticks: int = 0
    moves: int = 0
    collected: set = field(default_factory=set)
    finalized: bool = False


def build_level(level_id, width, height, start, exit_pos, walls, traps, stars):
    """Validate placements and construct an immutable Level."""
    if not level_id or len(level_id) > 16:
        raise DomainError("level id")
    for atom in (level_id,):
        if any(ch in "=,:" for ch in atom):
            raise DomainError("level id")
    if not (2 <= width <= 12 and 2 <= height <= 12):
        raise DomainError("board size")
    board = lambda p: 0 <= p[0] < width and 0 <= p[1] < height
    if not board(start) or not board(exit_pos):
        raise DomainError("coordinate")
    if start == exit_pos:
        raise DomainError("start equals exit")
    wall_set, trap_set, star_set = set(walls), set(traps), set(stars)
    if len(wall_set) != len(walls) or len(trap_set) != len(traps):
        raise DomainError("duplicate wall or trap")
    if len(star_set) != len(stars):
        raise DomainError("duplicate star")
    for group in (wall_set, trap_set, star_set):
        if any(not board(p) for p in group):
            raise DomainError("coordinate")
    if wall_set & trap_set:
        raise DomainError("wall trap overlap")
    if start in wall_set or start in trap_set:
        raise DomainError("bad start")
    if exit_pos in wall_set or exit_pos in trap_set:
        raise DomainError("bad exit")
    if star_set & (wall_set | trap_set | {start, exit_pos}):
        raise DomainError("bad star")
    return Level(level_id, width, height, start, exit_pos,
                 frozenset(wall_set), frozenset(trap_set), frozenset(star_set))


def new_run(level, run_id):
    """Create a fresh active run positioned at the start cell."""
    return RunState(level=level, run_id=run_id, pos=level.start)


def state_snapshot(state):
    """Capture the mutable fields needed by undo replay."""
    return {
        "pos": state.pos,
        "status": state.status,
        "ticks": state.ticks,
        "moves": state.moves,
        "collected": set(state.collected),
        "finalized": state.finalized,
    }


def restore_snapshot(state, snapshot):
    """Apply a captured snapshot to a run in place."""
    state.pos = snapshot["pos"]
    state.status = snapshot["status"]
    state.ticks = snapshot["ticks"]
    state.moves = snapshot["moves"]
    state.collected = set(snapshot["collected"])
    state.finalized = snapshot["finalized"]
