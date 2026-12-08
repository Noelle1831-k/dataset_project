"""Stateful commands, validation policy, and threshold-aware mutations."""

from domain import build_frame, apply_update
from journal import JournalLog
from lexer import ParseError, reject_unknown
from registry import Registry
import metrics
import search


class OperationEngine:
    """The command-facing domain service over a registry and journal."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, pairs: dict[str, str]) -> list[str]:
        """Create a frame, rejecting duplicate ids before mutation."""
        frame = build_frame(pairs)
        if self.registry.contains(frame.frame_id):
            raise ParseError("CONFLICT")
        self.registry.put(frame)
        version = self.journal.record(self.registry, "register")
        return [f"OK REGISTERED id={frame.frame_id} version={version} "
                f"total={self.registry.count()}"]

    def update(self, pairs: dict[str, str]) -> list[str]:
        """Apply mutable field changes to an existing frame."""
        if "id" not in pairs:
            raise ParseError("ARG")
        frame_id = pairs["id"]
        current = self.registry.get(frame_id)
        if current is None:
            raise ParseError("NOT_FOUND")
        changed = apply_update(current, pairs)
        self.registry.put(changed)
        version = self.journal.record(self.registry, "update")
        return [f"OK UPDATED id={frame_id} version={version}"]

    def remove(self, pairs: dict[str, str]) -> list[str]:
        """Remove exactly one frame, preserving a rollback snapshot."""
        if set(pairs) != {"id"}:
            raise ParseError("ARG")
        frame_id = pairs["id"]
        if self.registry.get(frame_id) is None:
            raise ParseError("NOT_FOUND")
        self.registry.remove(frame_id)
        version = self.journal.record(self.registry, "remove")
        return [f"OK REMOVED id={frame_id} version={version} "
                f"total={self.registry.count()}"]

    def inspect(self, pairs: dict[str, str]) -> list[str]:
        """Render one canonical frame record."""
        if set(pairs) != {"id"}:
            raise ParseError("ARG")
        frame = self.registry.get(pairs["id"])
        if frame is None:
            raise ParseError("NOT_FOUND")
        return [frame.record()]

    def filter(self, pairs: dict[str, str]) -> list[str]:
        """Apply predicates, stable sorting, and integer summary statistics."""
        criteria = search.parse_filter(pairs)
        frames = search.filter_frames(self.registry.ordered(), criteria)
        lines = [f"RESULT count={len(frames)}"]
        lines.extend(frame.record() for frame in frames)
        lines.append(metrics.format_stats(frames))
        lines.append(f"END count={len(frames)}")
        return lines

    def leaderboard(self, pairs: dict[str, str]) -> list[str]:
        """Rank frames by one integer metric with stable id tie-breaking."""
        metric, top = search.parse_leaderboard(pairs)
        ranked = search.top_frames(self.registry.ordered(), metric, top)
        lines = [f"RANK position={position} id={frame.frame_id} value={value}"
                 for position, frame, value in ranked]
        lines.append(f"END count={len(lines)}")
        return lines

    def rollback(self, pairs: dict[str, str]) -> list[str]:
        """Restore a journal snapshot and report the newly committed version."""
        if set(pairs) != {"version"}:
            raise ParseError("ARG")
        version = search.decode_version(pairs["version"])
        new_version = self.journal.rollback(self.registry, version)
        if new_version is None:
            raise ParseError("NOT_FOUND")
        return [f"OK ROLLED_BACK to={version} version={new_version} "
                f"total={self.registry.count()}"]
