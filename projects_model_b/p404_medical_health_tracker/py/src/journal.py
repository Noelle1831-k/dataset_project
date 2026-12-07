"""Snapshot journal and deterministic rollback replay."""
from typing import Dict, List

from domain import User
from registry import Registry


class JournalLog:
    """A bounded stack of detached registry snapshots."""

    def __init__(self, registry: Registry, limit: int = 64) -> None:
        self.registry = registry
        self.limit = limit
        self.snapshots: List[Dict[str, User]] = [registry.clone_users()]

    def depth(self) -> int:
        """Number of mutations currently reversible."""
        return len(self.snapshots) - 1

    def capture(self) -> None:
        """Record the post-mutation state and retire the oldest snapshot."""
        self.snapshots.append(self.registry.clone_users())
        if len(self.snapshots) > self.limit + 1:
            del self.snapshots[0]

    def rollback(self, steps: int) -> bool:
        """Restore the state before the last `steps` mutations."""
        available = len(self.snapshots) - 1
        if steps < 1 or steps > available:
            return False
        target = len(self.snapshots) - 1 - steps
        self.registry.replace_users(self.snapshots[target])
        del self.snapshots[target + 1:]
        return True

    def reset(self) -> None:
        """Discard history while preserving the current state as baseline."""
        self.snapshots = [self.registry.clone_users()]
