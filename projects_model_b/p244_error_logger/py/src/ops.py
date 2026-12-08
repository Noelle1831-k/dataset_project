"""Stateful domain operations, policies, and rollback orchestration."""
from typing import Dict, List, Tuple
from domain import make_record, valid_severity
from journal import JournalLog
from lexer import ParseError, decode_int, decode_message, decode_name, require_keys
from registry import Registry

REGISTER_KEYS = ("id", "project", "module", "severity", "occurrences", "msg")
UPDATE_KEYS = ("id", "severity", "occurrences", "msg")


class OperationEngine:
    """Applies validated commands to a registry and records undo state."""

    def __init__(self, registry: Registry, journal: JournalLog) -> None:
        self.registry = registry
        self.journal = journal

    def _severity_arg(self, args: Dict[str, str]) -> str:
        value = decode_name(args["severity"])
        if not valid_severity(value):
            raise ParseError("ARG")
        return value

    def register(self, args: Dict[str, str]) -> Tuple[bool, List[str]]:
        """Create one error with a unique id and initial OPEN policy."""
        require_keys(args, REGISTER_KEYS, ("id", "project", "module", "severity"))
        error_id = decode_name(args["id"], 16)
        project = decode_name(args["project"], 20)
        module = decode_name(args["module"], 20)
        severity = self._severity_arg(args)
        occurrences = decode_int(args.get("occurrences", "1"), 1, 1000)
        message = decode_message(args.get("msg", "UNSPECIFIED"))
        if self.registry.has(error_id):
            return False, ["ERR DUPLICATE"]
        self.journal.record(self.registry.snapshot())
        tick = self.registry.bump_tick()
        record = make_record(error_id, project, module, severity, occurrences, message, tick)
        self.registry.add(record)
        return True, ["OK REGISTERED id=%s tick=%d score=%d"
                      % (error_id, tick, record.score(tick))]

    def update(self, args: Dict[str, str]) -> Tuple[bool, List[str]]:
        """Patch mutable fields while preserving identity and lifecycle."""
        require_keys(args, UPDATE_KEYS, ("id",))
        if not any(key in args for key in ("severity", "occurrences", "msg")):
            raise ParseError("ARG")
        error_id = decode_name(args["id"], 16)
        record = self.registry.get(error_id)
        if record is None:
            return False, ["ERR NOT_FOUND"]
        severity = self._severity_arg(args) if "severity" in args else record.severity
        occurrences = (decode_int(args["occurrences"], 1, 1000)
                       if "occurrences" in args else record.occurrences)
        message = (decode_message(args["msg"]) if "msg" in args else record.message)
        self.journal.record(self.registry.snapshot())
        tick = self.registry.bump_tick()
        record.severity = severity
        record.occurrences = occurrences
        record.message = message
        record.updated_tick = tick
        return True, ["OK UPDATED id=%s tick=%d score=%d"
                      % (error_id, tick, record.score(tick))]

    def resolve(self, args: Dict[str, str]) -> Tuple[bool, List[str]]:
        """Close an open error exactly once."""
        require_keys(args, ("id",), ("id",))
        error_id = decode_name(args["id"], 16)
        record = self.registry.get(error_id)
        if record is None:
            return False, ["ERR NOT_FOUND"]
        if record.status == "RESOLVED":
            return False, ["ERR STATE"]
        self.journal.record(self.registry.snapshot())
        tick = self.registry.bump_tick()
        record.status = "RESOLVED"
        record.updated_tick = tick
        return True, ["OK RESOLVED id=%s tick=%d" % (error_id, tick)]

    def rollback(self, args: Dict[str, str]) -> Tuple[bool, List[str]]:
        """Restore a prior snapshot without journaling the rollback itself."""
        require_keys(args, ("steps",), ("steps",))
        steps = decode_int(args["steps"], 1, 1000)
        if self.journal.is_empty():
            return False, ["ERR EMPTY"]
        snapshot = self.journal.rewind(steps)
        if snapshot is None:
            return False, ["ERR RANGE"]
        self.registry.restore(snapshot)
        return True, ["OK ROLLBACK steps=%d tick=%d records=%d"
                      % (steps, self.registry.tick, self.registry.count())]
