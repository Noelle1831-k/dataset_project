"""Stateful mutation operations and score-tier policy triggers."""
from domain import FEATURED_THRESHOLD, LANDMARK_THRESHOLD, build_item, revise_item
from journal import JournalLog
from lexer import LexError, parse_int, parse_slug
from registry import Registry


def score_tier(score):
    """Classify a score using the two discovery alert thresholds."""
    if score >= LANDMARK_THRESHOLD:
        return "landmark"
    if score >= FEATURED_THRESHOLD:
        return "featured"
    return "emerging"


class OperationEngine:
    """Coordinates validation, repository mutation and journal commits."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry.snapshot())

    def _commit(self):
        return self.journal.record(self.registry.snapshot())

    def register(self, fields):
        """Create an item, returning (ok, output-or-code)."""
        try:
            item = build_item(fields)
            if self.registry.get(item.ident) is not None:
                return False, "CONFLICT"
            self.registry.add(item)
            version = self._commit()
            return True, "OK REGISTER id={} version={} tier={}".format(
                item.ident, version, score_tier(item.score)
            )
        except LexError:
            return False, "BAD_ARG"

    def update(self, fields):
        """Patch an existing item and commit a fresh snapshot."""
        try:
            old = self.registry.get(parse_slug(fields.get("id", "")))
            if old is None:
                return False, "NOT_FOUND"
            item = revise_item(old, fields)
            self.registry.replace(item)
            version = self._commit()
            return True, "OK UPDATE id={} version={} tier={}".format(
                item.ident, version, score_tier(item.score)
            )
        except LexError:
            return False, "BAD_ARG"

    def remove(self, fields):
        """Delete an existing item and record the new state."""
        try:
            if set(fields) != {"id"}:
                return False, "BAD_ARG"
            ident = parse_slug(fields["id"])
            if not self.registry.remove(ident):
                return False, "NOT_FOUND"
            version = self._commit()
            return True, "OK REMOVE id={} version={}".format(ident, version)
        except LexError:
            return False, "BAD_ARG"

    def rollback(self, fields):
        """Restore an addressable snapshot as a brand-new version."""
        try:
            if set(fields) != {"version"}:
                return False, "BAD_ARG"
            target = parse_int(fields["version"], 0)
            previous = self.journal.current()
            if not self.journal.contains(target):
                return False, "RANGE"
            self.registry.restore(self.journal.replay(target))
            version = self._commit()
            return True, "OK ROLLBACK from={} target={} version={}".format(
                previous, target, version
            )
        except LexError:
            return False, "BAD_ARG"
