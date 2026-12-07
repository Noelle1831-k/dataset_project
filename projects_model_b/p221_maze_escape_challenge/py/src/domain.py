"""Maze geometry, run entities and domain invariants."""

from dataclasses import dataclass

WALL = 1
FLOOR = 2
TRAP = 3
EXIT = 4

ACTIVE = "ACTIVE"
ESCAPED = "ESCAPED"
EXHAUSTED = "EXHAUSTED"


@dataclass
class RunState:
    """One indexed expedition with immutable level geometry."""

    run_id: int
    level: int
    height: int
    width: int
    budget: int
    pos_r: int = 0
    pos_c: int = 0
    energy: int = 0
    steps: int = 0
    traps: int = 0
    status: str = ACTIVE

    @property
    def exit_r(self):
        return self.height - 1

    @property
    def exit_c(self):
        return self.width - 1

    @property
    def active(self):
        return self.status == ACTIVE


def level_height(level):
    """Return deterministic maze height for a level."""
    return 7 + (level - 1) % 3


def level_width(level):
    """Return deterministic maze width for a level."""
    return 8 + (level - 1) % 4


def make_run(run_id, level, budget):
    """Build a fresh run at the origin with full energy."""
    return RunState(run_id, level, level_height(level), level_width(level), budget,
                    energy=budget, steps=0, traps=0, status=ACTIVE)


def in_bounds(run, row, col):
    """Check whether a coordinate belongs to the run's maze."""
    return 0 <= row < run.height and 0 <= col < run.width


def on_corridor(run, row, col):
    """Identify the guaranteed start-to-exit corridor."""
    return (row == 0 or (col == run.width - 2 and row >= 1)
            or (row == run.height - 1 and col >= run.width - 2))


def raw_tile(run, row, col):
    """Compute a maze tile before start/exit overrides."""
    if on_corridor(run, row, col):
        if (row * 31 + col * 17 + run.level * 19) % 23 == 0:
            return TRAP
        return FLOOR
    if row == 0 or col == 0 or row == run.height - 1 or col == run.width - 1:
        return WALL
    marker = (row * 11 + col * 7 + run.level * 5) % 9
    return FLOOR if marker >= 6 else WALL


def tile_type(run, row, col):
    """Resolve a visible tile name for INSPECT."""
    if not in_bounds(run, row, col):
        return None
    if row == 0 and col == 0:
        return "START"
    if row == run.exit_r and col == run.exit_c:
        return "EXIT"
    tile = raw_tile(run, row, col)
    return {WALL: "WALL", FLOOR: "FLOOR", TRAP: "TRAP"}[tile]


def invariant_holds(run):
    """Verify core state bounds used by operations and snapshots."""
    if run.status not in (ACTIVE, ESCAPED, EXHAUSTED):
        return False
    if run.energy < 0 or run.energy > run.budget:
        return False
    if run.steps < 0 or run.traps < 0 or run.traps > run.steps:
        return False
    return in_bounds(run, run.pos_r, run.pos_c)


def snapshot(run):
    """Capture the mutable state needed for undo replay."""
    return {
        "pos_r": run.pos_r,
        "pos_c": run.pos_c,
        "energy": run.energy,
        "steps": run.steps,
        "traps": run.traps,
        "status": run.status,
    }


def restore(run, saved):
    """Restore a previously captured mutable snapshot."""
    run.pos_r = saved["pos_r"]
    run.pos_c = saved["pos_c"]
    run.energy = saved["energy"]
    run.steps = saved["steps"]
    run.traps = saved["traps"]
    run.status = saved["status"]
    return run
