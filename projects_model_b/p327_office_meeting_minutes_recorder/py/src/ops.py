"""Stateful registry operations, lifecycle policy and rollback replay."""

from typing import List

from domain import MUTABLE_FIELDS, apply_update, build_record
from journal import JournalLog
from lexer import InputError, parse_int, valid_name
from registry import Registry


class OperationEngine:
    """Coordinates the repository and the mutation journal."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def _schema(self, args: dict, required: set, optional: set) -> None:
        unknown = set(args) - required - optional
        if unknown:
            raise InputError("ARG", "unknown-field")
        missing = required - set(args)
        if missing:
            raise InputError("ARG", "missing-field")

    def register(self, args: dict) -> List[str]:
        """Create a fresh draft record."""
        allowed = {"id", "title", "dept", "date", "duration", "attendees",
                   "owner", "actions", "decisions"}
        self._schema(args, {"id", "title", "dept", "date", "duration", "attendees"}, allowed)
        record_id = valid_name(args["id"], 16)
        if self.registry.has(record_id):
            raise InputError("DUPLICATE", "existing-id")
        record = build_record(args)
        self.journal.record(record.id, None)
        self.registry.put(record)
        return [f"OK REGISTER id={record.id} version={record.version}"]

    def update(self, args: dict) -> List[str]:
        """Apply one atomic amendment and checkpoint the prior state."""
        self._schema(args, {"id"}, set(MUTABLE_FIELDS))
        record_id = valid_name(args["id"], 16)
        record = self.registry.get(record_id)
        if record is None:
            raise InputError("NOTFOUND", "missing-id")
        payload = {key: value for key, value in args.items() if key != "id"}
        amended = apply_update(record, payload)
        self.journal.record(record.id, record)
        self.registry.put(amended)
        return [f"OK UPDATE id={amended.id} version={amended.version}"]

    def remove(self, args: dict) -> List[str]:
        """Remove an active record, preserving a rewind point."""
        self._schema(args, {"id"}, set())
        record_id = valid_name(args["id"], 16)
        record = self.registry.get(record_id)
        if record is None:
            raise InputError("NOTFOUND", "missing-id")
        self.journal.record(record.id, record)
        self.registry.remove(record.id)
        return [f"OK REMOVE id={record.id}"]

    def rollback(self, args: dict) -> List[str]:
        """Replay one or more per-record snapshots."""
        self._schema(args, {"id"}, {"steps"})
        record_id = valid_name(args["id"], 16)
        steps = parse_int(args.get("steps", "1"), 1, 10)
        if steps > self.journal.depth(record_id):
            raise InputError("EMPTY", "no-snapshots")
        snapshots = self.journal.consume(record_id, steps)
        if snapshots is None:
            raise InputError("EMPTY", "no-snapshots")
        final = None
        for snapshot in snapshots:
            final = snapshot
            if snapshot is None:
                self.registry.remove(record_id)
            else:
                self.registry.put(snapshot)
        if final is None:
            return [f"OK ROLLBACK id={record_id} state=absent version=0"]
        return [f"OK ROLLBACK id={record_id} version={final.version}"]

    def inspect(self, args: dict) -> List[str]:
        """Expose a record and its remaining rewind depth."""
        self._schema(args, {"id"}, set())
        record_id = valid_name(args["id"], 16)
        record = self.registry.get(record_id)
        if record is None:
            raise InputError("NOTFOUND", "missing-id")
        depth = self.journal.depth(record_id)
        return [f"OK INSPECT {record.detail()} journal={depth}"]
