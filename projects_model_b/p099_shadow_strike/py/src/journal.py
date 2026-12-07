"""Inverse transaction journal used by deterministic rollback."""

from dataclasses import dataclass
from domain import ACTIVE


class JournalError(Exception):
    """Journal depth or replay failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Entry:
    """A reversible mutation with the scalar values that preceded it."""

    kind: str
    first_id: str
    second_id: str = ""
    score_before: int = 0
    strikes_before: int = 0
    detections_before: int = 0
    target_active_before: bool = True
    alert_before: int = 0
    turn_before: int = 0
    status_before: str = ACTIVE
    silent_before: int = 0


class JournalLog:
    """A bounded LIFO log whose records can rebuild prior state."""

    def __init__(self, capacity=2048):
        self.capacity = capacity
        self.entries = []

    def clear(self):
        """Discard history after a fresh INIT."""
        self.entries = []

    def depth(self):
        """Current number of reversible mutations."""
        return len(self.entries)

    def _append(self, entry):
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append(entry)

    def record_deploy(self, kind, entity_id):
        """Record the insertion of one registry entity."""
        self._append(Entry(kind, entity_id))

    def record_strike(
        self,
        agent_id,
        target_id,
        score,
        strikes,
        detections,
        target_active,
        alert,
        turn,
        status,
        silent_hits,
    ):
        """Capture all counters needed to undo one strike."""
        entry = Entry(
            "strike",
            agent_id,
            target_id,
            score,
            strikes,
            detections,
            target_active,
            alert,
            turn,
            status,
            silent_hits,
        )
        self._append(entry)

    def rollback(self, steps, registry, mission):
        """Undo exactly steps records or fail without partial mutation."""
        if steps < 1:
            raise JournalError("RANGE")
        if not self.entries:
            raise JournalError("EMPTY")
        if steps > len(self.entries):
            raise JournalError("LIMIT")
        reverted = 0
        while reverted < steps:
            entry = self.entries.pop()
            if entry.kind == "agent":
                registry.remove_agent(entry.first_id)
            elif entry.kind == "target":
                registry.remove_target(entry.first_id)
            elif entry.kind == "strike":
                agent = registry.get_agent(entry.first_id)
                target = registry.get_target(entry.second_id)
                agent.score = entry.score_before
                agent.strikes = entry.strikes_before
                agent.detections = entry.detections_before
                target.active = entry.target_active_before
                mission.alert = entry.alert_before
                mission.turn = entry.turn_before
                mission.status = entry.status_before
                mission.silent_hits = entry.silent_before
            reverted += 1
        return reverted
