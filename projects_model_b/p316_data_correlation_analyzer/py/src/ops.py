"""Stateful mutation operations, id extraction and strength policy."""
from lexer import LexError, parse_id, parse_positive
from domain import (
    build_observation,
    validate_patch,
    classify,
    direction,
    JOURNAL_LIMIT,
)


def take_id(kv):
    """Split a decoded key map into a validated id plus the remaining columns."""
    raw = kv.get("id")
    if raw is None:
        raise LexError("ARG", "id")
    rest = {key: value for key, value in kv.items() if key != "id"}
    return parse_id(raw), rest


def summarize(r_bp):
    """Policy rollup: direction token plus strength bucket for a coefficient."""
    return direction(r_bp), classify(r_bp)


class OperationEngine:
    """Applies guarded mutations and keeps the journal frame ordering honest."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, kv):
        """Create one observation; a duplicate or over-capacity insert is rejected."""
        oid, fields = take_id(kv)
        observation = build_observation(oid, fields)
        snapshot = self.repo.snapshot()
        self.repo.add(observation)
        self.journal.push(snapshot)
        return [
            "OK REGISTER id={0} fields={1} total={2}".format(
                oid, len(observation.values), self.repo.count()
            )
        ]

    def update(self, kv):
        """Patch one observation, counting only genuinely changed columns."""
        oid, fields = take_id(kv)
        self.repo.require(oid)
        patch = validate_patch(fields)
        snapshot = self.repo.snapshot()
        changed = self.repo.patch(oid, patch)
        self.journal.push(snapshot)
        row = self.repo.require(oid)
        return [
            "OK UPDATE id={0} fields={1} changed={2} total={3}".format(
                oid, len(row.values), changed, self.repo.count()
            )
        ]

    def remove(self, kv):
        """Drop exactly one addressed observation."""
        if len(kv) != 1 or "id" not in kv:
            raise LexError("ARG", "remove")
        oid = parse_id(kv["id"])
        self.repo.require(oid)
        snapshot = self.repo.snapshot()
        self.repo.remove(oid)
        self.journal.push(snapshot)
        return [
            "OK REMOVE id={0} total={1}".format(oid, self.repo.count())
        ]

    def rollback(self, kv):
        """Replay the newest frames, restoring the deepest reachable snapshot."""
        allowed = {"n"}
        extra = [key for key in kv if key not in allowed]
        if extra:
            raise LexError("ARG", extra[0])
        depth = self.journal.depth()
        if depth == 0:
            raise LexError("NO_HISTORY", "journal")
        window = 1
        if "n" in kv:
            window = parse_positive(kv["n"], 1, JOURNAL_LIMIT, "ARG")
        snapshot, restored = self.journal.pop(window)
        if snapshot is not None:
            self.repo.restore(snapshot)
        return [
            "OK ROLLBACK restored={0} depth={1}".format(
                restored, self.journal.depth()
            )
        ]
