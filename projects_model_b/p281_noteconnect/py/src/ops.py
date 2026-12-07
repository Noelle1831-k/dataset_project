"""Stateful notebook operations and policy enforcement."""

from dataclasses import dataclass

from domain import DomainError, build_note, link_notes, should_alert, unlink_all
from journal import JournalError


@dataclass
class Outcome:
    """Uniform command result: optional error code plus output lines."""

    ok: bool
    code: str
    lines: list


def success(*lines):
    """Build a successful outcome."""
    return Outcome(True, "", list(lines))


def failure(code):
    """Build a failed outcome with no output."""
    return Outcome(False, code, [])


class OperationEngine:
    """Applies mutations while recording rollback snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def add(self, note_id, title, tag, score):
        """Register a note; reject duplicate ids."""
        if self.registry.has(note_id):
            return failure("EXISTS")
        note = build_note(note_id, title, tag, score)
        self.journal.record(self.registry.notes)
        self.registry.add(note)
        lines = [f"OK ADD {note_id}"]
        if should_alert(score):
            lines.append(f"ALERT {note_id} HIGH")
        return success(*lines)

    def link(self, source, target):
        """Create an undirected semantic connection."""
        if source == target:
            return failure("BAD_ARG")
        if not self.registry.has(source) or not self.registry.has(target):
            return failure("NOT_FOUND")
        if target in self.registry.get(source).links:
            return failure("EXISTS")
        self.journal.record(self.registry.notes)
        try:
            link_notes(self.registry.notes, source, target)
        except DomainError as error:
            return failure(error.code)
        return success(f"OK LINK {source} {target}")

    def update(self, note_id, tag, score):
        """Replace a note's tag and score."""
        note = self.registry.get(note_id)
        if note is None:
            return failure("NOT_FOUND")
        self.journal.record(self.registry.notes)
        note.tag = tag
        note.score = score
        lines = [f"OK UPDATE {note_id}"]
        if should_alert(score):
            lines.append(f"ALERT {note_id} HIGH")
        return success(*lines)

    def remove(self, note_id):
        """Remove a note and detach all incident edges."""
        if not self.registry.has(note_id):
            return failure("NOT_FOUND")
        self.journal.record(self.registry.notes)
        unlink_all(self.registry.notes, note_id)
        self.registry.remove(note_id)
        return success(f"OK REMOVE {note_id} notes={self.registry.count()}")

    def rollback(self, steps):
        """Replay a journal prefix and report the restored size."""
        try:
            self.journal.rollback(steps, self.registry)
        except JournalError as error:
            return failure(error.code)
        return success(f"OK ROLLBACK {steps} notes={self.registry.count()}")
