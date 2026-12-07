"""Stateful register/update/remove/step policies and journal coordination."""
from dataclasses import replace

from domain import DomainError, ST_RANGE, check_evolved, update_body
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Owns the repository, simulation clock and undo history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.steps = 0
        self.time = 0

    def meta(self):
        """Snapshot the scalar simulation clock."""
        return {"steps": self.steps, "time": self.time}

    def record(self):
        """Capture current state immediately before a successful mutation."""
        self.journal.record(self.registry.snapshot(), self.meta())

    def register(self, body):
        """Insert a validated body without disturbing existing values."""
        self.registry.ensure_new(body.ident)
        self.record()
        self.registry.add(body)
        return body

    def update(self, ident, changes):
        """Patch one body after all patch fields have been validated."""
        current = self.registry.get(ident)
        revised = update_body(current, changes)
        self.record()
        self.registry.replace(revised)
        return revised

    def remove(self, ident):
        """Delete one body, recording its pre-removal registry."""
        current = self.registry.get(ident)
        self.record()
        self.registry.remove(ident)
        return current

    def step(self, ticks, gravity):
        """Advance all bodies together using discrete constant acceleration."""
        advanced = []
        for body in self.registry.all_bodies():
            new_v = body.v + gravity * ticks
            new_x = body.x + body.v * ticks + gravity * ticks * (ticks + 1) // 2
            try:
                check_evolved(new_x, new_v)
            except DomainError as exc:
                if exc.code == ST_RANGE:
                    continue
                raise
            advanced.append(replace(body, x=new_x, v=new_v))
        if len(advanced) != self.registry.count():
            raise DomainError(ST_RANGE, "step state range")
        self.record()
        for body in advanced:
            self.registry.replace(body)
        self.steps += 1
        self.time += ticks
        return self.registry.count()

    def rollback(self, count):
        """Restore the snapshot taken before the nth latest mutation."""
        entry = self.journal.rewind(count)
        self.registry.restore(entry["bodies"])
        self.steps = entry["meta"]["steps"]
        self.time = entry["meta"]["time"]
        return self.registry.count()

    def history_size(self):
        """Remaining restorable snapshots."""
        return self.journal.size()
