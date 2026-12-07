"""Bounded transaction journal providing exact state rollback."""

from __future__ import annotations

from lexer import LexError
from registry import Registry

MAX_SNAPSHOTS = 256


class JournalLog:
    """A stack of detached pre-mutation campaign images."""

    def __init__(self) -> None:
        self._frames: list[dict] = []

    def clear(self) -> None:
        """Drop history when a new campaign starts."""
        self._frames = []

    def depth(self) -> int:
        """Number of currently replayable transactions."""
        return len(self._frames)

    def record(self, registry: Registry) -> None:
        """Capture state before a mutation, retaining the newest window."""
        self._frames.append(registry.snapshot())
        if len(self._frames) > MAX_SNAPSHOTS:
            self._frames.pop(0)

    def rollback(self, registry: Registry, steps: int) -> int:
        """Restore the Nth previous frame and report the actual depth."""
        if steps < 1 or steps > 12:
            raise LexError("BAD_ARG")
        if steps > len(self._frames):
            raise LexError("NOT_FOUND")
        restored = 0
        while restored < steps:
            state = self._frames.pop()
            registry.restore(state)
            restored += 1
        return restored

    def usage(self) -> int:
        """Compact count used by ranking stats."""
        return sum(1 for frame in self._frames if frame["initialized"])
