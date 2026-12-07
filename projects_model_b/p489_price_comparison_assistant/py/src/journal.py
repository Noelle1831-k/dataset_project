"""Transactional mutation journal with snapshot-based rollback."""
from __future__ import annotations

import domain
import registry


class JournalLog:
    """Stores the full pre-mutation registry state for each success."""

    def __init__(self) -> None:
        self._snapshots: list[dict[str, domain.Offer]] = []

    def __len__(self) -> int:
        """Number of currently replayable mutations."""
        return len(self._snapshots)

    def capture(self, repo: registry.Repository) -> None:
        """Record state immediately before a validated mutation."""
        self._snapshots.append(repo.snapshot())

    def rollback(self, repo: registry.Repository, steps: int) -> int:
        """Restore the state N mutations back and discard the journal tail."""
        index = len(self._snapshots) - steps
        snapshot = self._snapshots[index]
        repo.restore(snapshot)
        del self._snapshots[index:]
        return len(repo)

    def clear(self) -> None:
        """Drop history when a fresh process is initialized."""
        self._snapshots.clear()
