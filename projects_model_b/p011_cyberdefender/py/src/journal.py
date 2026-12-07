"""Mutation journal and deterministic inverse replay."""
from typing import List, Optional, Tuple

from domain import Threat
from registry import Registry

RestoreEntry = Tuple[str, str, Optional[Threat]]

class JournalLog:
    """LIFO log of prior record images for one-step or multi-step rollback."""

    def __init__(self) -> None:
        self._entries: List[RestoreEntry] = []

    def record_restore(self, previous: Threat) -> None:
        """Journal an update that can be undone by restoring `previous`."""
        self._entries.append(("restore", previous.id, previous.copy()))

    def record_delete(self, previous: Threat) -> None:
        """Journal a removal; replaying it deletes the identifier again."""
        self._entries.append(("delete", previous.id, previous.copy()))

    def depth(self) -> int:
        """Count pending undo steps."""
        return len(self._entries)

    def rollback(self, registry: Registry, count: int) -> Tuple[int, int]:
        """Undo up to `count` entries, returning (applied, remaining)."""
        applied = 0
        while applied < count and self._entries:
            kind, tid, previous = self._entries.pop()
            if kind == "restore" and previous is not None:
                registry.put(previous.copy())
            else:
                registry.remove(tid)
            applied += 1
        return applied, len(self._entries)
