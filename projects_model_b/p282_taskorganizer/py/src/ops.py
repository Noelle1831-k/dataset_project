"""Stateful task mutations, policy checks and journal recording."""
from domain import DomainError, build_task, score
from lexer import as_id, as_int, ensure_keys, LexError
import journal


class OperationEngine:
    """Applies commands to a registry and snapshots successful changes."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = journal.JournalLog()
        self.journal.record(self.registry, "init")

    def register(self, args):
        fields = ensure_keys(args, ("id", "pri", "start", "dur", "done"), ("id", "pri", "start", "dur"))
        values = self._decode(fields, require_all=True)
        task = build_task(values)
        conflict = self.registry.find_conflict(task)
        if conflict is not None:
            raise DomainError("OVERLAP")
        self.registry.add(task)
        self.journal.record(self.registry, "register")
        return "OK REGISTER id=%s score=%d" % (task.task_id, score(task))

    def update(self, args):
        fields = ensure_keys(args, ("id", "pri", "start", "dur", "done"), ("id",))
        if not ({"pri", "start", "dur", "done"} & set(fields)):
            raise LexError("keys")
        task_id = as_id(fields.pop("id"))
        current = self.registry.get(task_id)
        values = self._decode(fields, base=current)
        candidate = build_task(values)
        conflict = self.registry.find_conflict(candidate, exclude=task_id)
        if conflict is not None:
            raise DomainError("OVERLAP")
        self.registry.tasks[task_id] = candidate
        self.journal.record(self.registry, "update")
        return "OK UPDATE id=%s score=%d" % (task_id, score(candidate))

    def remove(self, args):
        fields = ensure_keys(args, ("id",), ("id",))
        task = self.registry.remove(as_id(fields["id"]))
        self.journal.record(self.registry, "remove")
        return "OK REMOVE id=%s" % task.task_id

    def rollback(self, args):
        fields = ensure_keys(args, ("steps",), ("steps",))
        steps = as_int(fields["steps"], 1, 100)
        self.registry = self.journal.rollback(steps)
        total, _, _ = self.registry.counters()
        return "OK ROLLBACK steps=%d count=%d" % (steps, total)

    def _decode(self, fields, base=None, require_all=False):
        values = {}
        values["id"] = as_id(fields["id"]) if "id" in fields else base.task_id
        values["pri"] = as_int(fields["pri"], 1, 5) if "pri" in fields else (base.pri if base else 0)
        values["start"] = as_int(fields["start"], 0, 1000) if "start" in fields else (base.start if base else -1)
        values["dur"] = as_int(fields["dur"], 1, 500) if "dur" in fields else (base.dur if base else 0)
        values["done"] = as_int(fields["done"], 0, 1) if "done" in fields else (base.done if base else 0)
        if require_all and base is None and not {"pri", "start", "dur"}.issubset(fields):
            raise LexError("keys")
        return values
