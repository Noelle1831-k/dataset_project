"""Indexed frame repository and aggregate catalog counters."""

from domain import Frame


class Registry:
    """An id-indexed collection that preserves no insertion-order dependence."""

    def __init__(self) -> None:
        self._frames: dict[str, Frame] = {}

    def contains(self, frame_id: str) -> bool:
        """Report whether an identifier exists."""
        return frame_id in self._frames

    def get(self, frame_id: str) -> Frame | None:
        """Look up one frame without raising."""
        return self._frames.get(frame_id)

    def put(self, frame: Frame) -> None:
        """Insert or replace a frame under its immutable id."""
        self._frames[frame.frame_id] = frame

    def remove(self, frame_id: str) -> None:
        """Delete a frame that the caller already resolved."""
        del self._frames[frame_id]

    def count(self) -> int:
        """Return the number of cataloged frames."""
        return len(self._frames)

    def ordered(self) -> list[Frame]:
        """Return frames in deterministic ascending-id order."""
        return [self._frames[key] for key in sorted(self._frames)]

    def aggregate(self) -> dict[str, int]:
        """Count active and retired frames for stateful policy checks."""
        counts = {"active": 0, "retired": 0}
        for frame in self._frames.values():
            counts[frame.status] += 1
        return counts

    def snapshot(self) -> list[Frame]:
        """Create a deep snapshot suitable for journal storage."""
        return [frame.clone() for frame in self.ordered()]

    def restore(self, frames: list[Frame]) -> None:
        """Replace all state from an independent journal snapshot."""
        self._frames = {frame.frame_id: frame.clone() for frame in frames}
