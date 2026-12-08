"""Transactional snapshot log with replay support for rollback."""

from dataclasses import dataclass
from typing import Any, Dict, List, Optional


@dataclass
class JournalEntry:
    """One pre-mutation snapshot and the operation that followed it."""
    kind: str
    state: Dict[str, Any]
    squads: Dict[str, dict]


class JournalLog:
    """A bounded-by-usage stack of deterministic pre-mutation snapshots."""

    def __init__(self) -> None:
        self.entries: List[JournalEntry] = []

    def clear(self) -> None:
        """Discard history, normally when INIT resets the world."""
        self.entries = []

    def record(self, kind: str, state: Dict[str, Any], squads: Dict[str, dict]) -> None:
        """Capture a deep-enough copy before applying a mutation."""
        state_copy = dict(state)
        squad_copy = {sid: dict(fields) for sid, fields in squads.items()}
        self.entries.append(JournalEntry(kind=kind, state=state_copy, squads=squad_copy))

    def depth(self) -> int:
        """Expose the number of currently available undo steps."""
        return len(self.entries)

    def replay(self, steps: int) -> Optional[JournalEntry]:
        """Restore the state preceding the Nth newest mutation."""
        if steps < 1 or steps > len(self.entries):
            return None
        index = len(self.entries) - steps
        entry = self.entries[index]
        del self.entries[index:]
        return entry
