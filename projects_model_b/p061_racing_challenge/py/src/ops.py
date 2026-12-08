"""Stateful racing operations, validation, and journal integration."""

from domain import VEHICLES, advance_one, build_racer, is_active
from journal import JournalLog
from lexer import LexError, parse_choice, parse_id, parse_int, reject_extra, require
from registry import Registry

TRACKS = ("city", "desert", "alpine")


class OperationEngine:
    """Owns the registry, journal, and global simulation tick."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.tick = 0

    def _snapshot(self):
        self.journal.record(self.registry.snapshot(), self.tick)

    def register(self, params):
        """Create one racer with validated optional performance values."""
        reject_extra(params, ("id", "track", "vehicle", "skill", "fuel", "boost"))
        require(params, ("id", "track", "vehicle"))
        racer_id = parse_id(params["id"])
        track = parse_choice(params["track"], TRACKS)
        vehicle = parse_choice(params["vehicle"], VEHICLES)
        skill = parse_int(params.get("skill", "50"), 0, 100)
        fuel = parse_int(params.get("fuel", "100"), 0, 1000)
        boost = parse_int(params.get("boost", "0"), 0, 20)
        if self.registry.contains(racer_id):
            raise LexError("DUPLICATE")
        racer = build_racer(racer_id, track, vehicle, skill, fuel, boost)
        self._snapshot()
        self.registry.add(racer)
        return [f"OK REGISTER id={racer_id} track={track} vehicle={vehicle}"]

    def tune(self, params):
        """Set one or more performance attributes on an existing racer."""
        reject_extra(params, ("id", "skill", "fuel", "boost"))
        require(params, ("id",))
        racer_id = parse_id(params["id"])
        updates = {}
        if "skill" in params:
            updates["skill"] = parse_int(params["skill"], 0, 100)
        if "fuel" in params:
            updates["fuel"] = parse_int(params["fuel"], 0, 1000)
        if "boost" in params:
            updates["boost"] = parse_int(params["boost"], 0, 20)
        if not updates:
            raise LexError("ARG")
        racer = self.registry.get(racer_id)
        if racer is None:
            raise LexError("NOT_FOUND")
        self._snapshot()
        for key, value in updates.items():
            setattr(racer, key, value)
        return [
            f"OK TUNE id={racer_id} skill={racer.skill} fuel={racer.fuel} boost={racer.boost}"
        ]

    def advance(self, params):
        """Run a bounded number of deterministic ticks across active racers."""
        reject_extra(params, ("steps",))
        require(params, ("steps",))
        steps = parse_int(params["steps"], 1, 100)
        if self.registry.active_count() == 0:
            raise LexError("EMPTY")
        self._snapshot()
        for _ in range(steps):
            if not any(is_active(racer) for racer in self.registry.values()):
                break
            self.tick += 1
            for racer in self.registry.values():
                advance_one(racer, self.tick)
        return [f"OK ADVANCE steps={steps} tick={self.tick} active={self.registry.active_count()}"]

    def remove(self, params):
        """Remove one racer while retaining a rollback frame."""
        reject_extra(params, ("id",))
        require(params, ("id",))
        racer_id = parse_id(params["id"])
        if not self.registry.contains(racer_id):
            raise LexError("NOT_FOUND")
        self._snapshot()
        self.registry.remove(racer_id)
        return [f"OK REMOVE id={racer_id}"]

    def rollback(self, params):
        """Restore the state before the requested number of mutations."""
        reject_extra(params, ("steps",))
        require(params, ("steps",))
        steps = parse_int(params["steps"], 1, 50)
        if self.journal.size() == 0:
            raise LexError("EMPTY")
        if steps > self.journal.size():
            raise LexError("RANGE")
        racers, tick = self.journal.restore(steps)
        self.registry.replace(racers)
        self.tick = tick
        return [f"OK ROLLBACK restored={steps} tick={tick}"]
