"""Stateful board operations: initialization, unit creation, movement, undo."""

from domain import World, Unit, in_bounds, unit_score, valid_unit_fields
from lexer import parse_int, parse_team, parse_word, reject_keys, require_keys
from journal import Journal
from registry import Registry


class OperationEngine:
    """Policy engine owning world state, the unit registry and undo journal."""

    def __init__(self):
        self.world = World()
        self.registry = Registry()
        self.journal = Journal()

    def snapshot(self):
        """Capture the complete mutable state as plain data."""
        world = self.world
        header = {
            "rows": world.rows, "cols": world.cols, "budget": world.budget,
            "limit": world.limit, "goal_r": world.goal_r, "goal_c": world.goal_c,
            "energy": world.energy, "tick": world.tick,
            "claimed_by": world.claimed_by, "claimed_team": world.claimed_team,
            "ready": world.ready,
        }
        return {"world": header, "units": self.registry.snapshot()}

    def restore(self, snap):
        """Apply a previously captured snapshot to the live components."""
        header = snap["world"]
        self.world = World(**header)
        self.registry.restore(snap["units"])

    def initialize(self, pairs):
        """Reset the simulation from optional bounded INIT parameters."""
        allowed = ("rows", "cols", "budget", "limit", "goal_r", "goal_c")
        err = reject_keys(pairs, allowed)
        if err:
            return err, []
        defaults = {"rows": 5, "cols": 5, "budget": 100, "limit": 10,
                    "goal_r": 0, "goal_c": 0}
        for key, fallback in defaults.items():
            if key in pairs:
                value = parse_int(pairs[key], 0, 1000000000)
                if value is None:
                    return "ARG", []
                defaults[key] = value
        if defaults["rows"] < 1 or defaults["cols"] < 1 or defaults["rows"] > 20 or defaults["cols"] > 20:
            return "ARG", []
        if defaults["budget"] > 1000000000 or defaults["limit"] > 100000:
            return "ARG", []
        if defaults["goal_r"] >= defaults["rows"] or defaults["goal_c"] >= defaults["cols"]:
            return "ARG", []
        self.world = World(defaults["rows"], defaults["cols"], defaults["budget"],
                           defaults["limit"], defaults["goal_r"], defaults["goal_c"],
                           defaults["budget"], 0, "", "", True)
        self.registry.clear()
        self.journal.reset(self.snapshot())
        world = self.world
        return None, ["INIT %d %d %d %d %d" % (world.rows, world.cols, world.goal_r,
                                                world.goal_c, world.energy)]

    def add_unit(self, pairs):
        """Validate and register a unit, enforcing board and identity invariants."""
        if not self.world.ready:
            return "INIT", []
        required = ("id", "team", "r", "c", "power", "cost")
        allowed = required
        err = require_keys(pairs, required) or reject_keys(pairs, allowed)
        if err:
            return "ARG", []
        uid = parse_word(pairs["id"])
        team = parse_team(pairs["team"])
        r = parse_int(pairs["r"], 0, 19)
        c = parse_int(pairs["c"], 0, 19)
        power = parse_int(pairs["power"], 0, 10000)
        cost = parse_int(pairs["cost"], 0, 1000)
        if None in (uid, team, r, c, power, cost):
            return "ARG", []
        if not in_bounds(self.world, r, c):
            return "BOUNDS", []
        if self.registry.get(uid) is not None:
            return "DUP", []
        if len(self.registry.units) >= 64:
            return "FULL", []
        if self.registry.occupied(r, c):
            return "OCCUPIED", []
        if valid_unit_fields(team, r, c, power, cost) != 0:
            return "ARG", []
        unit = Unit(uid, team, r, c, power, cost)
        self.registry.add(unit)
        self.journal.record(self.snapshot())
        return None, ["ADD %s %s %d %d %d" % (uid, team, r, c, power)]

    def move_unit(self, pairs):
        """Apply a bounded move with energy, occupancy, turn and claim rules."""
        if not self.world.ready:
            return "INIT", []
        err = require_keys(pairs, ("id", "dr", "dc")) or reject_keys(pairs, ("id", "dr", "dc"))
        if err:
            return "ARG", []
        uid = parse_word(pairs["id"])
        dr = parse_int(pairs["dr"], -3, 3)
        dc = parse_int(pairs["dc"], -3, 3)
        if uid is None or dr is None or dc is None or (dr == 0 and dc == 0):
            return "ARG", []
        unit = self.registry.get(uid)
        if unit is None:
            return "NOTFOUND", []
        if self.world.tick >= self.world.limit:
            return "LIMIT", []
        if self.world.energy < unit.cost:
            return "ENERGY", []
        nr, nc = unit.r + dr, unit.c + dc
        if not in_bounds(self.world, nr, nc):
            return "BOUNDS", []
        if self.registry.occupied(nr, nc, uid):
            return "OCCUPIED", []
        unit.r, unit.c = nr, nc
        unit.moves += 1
        self.world.energy -= unit.cost
        self.world.tick += 1
        if self.world.claimed_by == "" and (nr, nc) == (self.world.goal_r, self.world.goal_c):
            self.world.claimed_by = uid
            self.world.claimed_team = unit.team
            unit.claimed = 1
        self.journal.record(self.snapshot())
        return None, ["MOVE %s %d %d %d %d" % (uid, nr, nc, self.world.energy, unit.claimed)]

    def undo(self, pairs):
        """Restore a snapshot a bounded number of mutations in the past."""
        if not self.world.ready:
            return "INIT", []
        err = reject_keys(pairs, ("n",))
        if err:
            return "ARG", []
        steps = parse_int(pairs.get("n", "1"), 1, 64)
        if steps is None:
            return "ARG", []
        snap, err = self.journal.undo(steps)
        if err:
            return err, []
        self.restore(snap)
        return None, ["UNDO %d %d" % (self.world.tick, steps)]

    def score_of(self, unit):
        """Expose unit scoring without leaking world internals."""
        return unit_score(unit, self.world)
