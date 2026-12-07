"""Stateful schedule operations, policy rules and greedy slot allocation."""
import domain
import lexer
from domain import Task, build_task
from journal import JournalLog
from registry import Registry


def outcome(ok, code="", lines=None):
    """Structured operation result consumed by the command router."""
    return {"ok": ok, "code": code, "lines": lines or []}


def decode(values, required, optional=()):
    """Decode validated task fields, returning (fields, error-detail)."""
    fields = {}
    for key in required:
        if key not in values:
            return None, "missing " + key
    for key in required + tuple(optional):
        if key not in values:
            continue
        raw = values[key]
        if key == "id":
            decoded = lexer.parse_word(raw, "id", domain.ID_MAX)
        elif key == "tag":
            decoded = lexer.parse_word(raw, "tag", domain.TAG_MAX)
        elif key == "pri":
            decoded = lexer.parse_int(raw, domain.PRI_MIN, domain.PRI_MAX, "pri")
        elif key == "dur":
            decoded = lexer.parse_int(raw, domain.DUR_MIN, domain.DUR_MAX, "dur")
        else:
            decoded = lexer.parse_int(raw, domain.DUE_MIN, domain.DUE_MAX, "due")
        if not decoded.ok():
            return None, decoded.error
        fields[key] = decoded.value
    return fields, ""


class OperationEngine:
    """Mutation policy: validation, duplicate guards, alerts and rollback."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry or Registry()
        self.journal = journal or JournalLog()
        self.revision = 1
        self.alerts = 0

    def _mutate(self):
        self.journal.record(self.registry.snapshot(), self.revision)
        self.revision += 1

    def add(self, values):
        fields, detail = decode(values, ("id", "pri", "dur", "due", "tag"))
        if detail:
            return outcome(False, "BAD_ARG " + detail)
        task, detail = build_task(fields["id"], fields["pri"], fields["dur"],
                                  fields["due"], fields["tag"])
        if detail:
            return outcome(False, "BAD_ARG " + detail)
        if self.registry.has(task.tid):
            return outcome(False, "DUPLICATE " + task.tid)
        self._mutate()
        self.registry.insert(task)
        if task.band() == domain.BAND_NOW:
            self.alerts += 1
        return outcome(True, lines=["OK ADD %s score=%d" % (task.tid, task.score())])

    def update(self, values):
        fields, detail = decode(values, ("id",), ("pri", "dur", "due", "tag"))
        if detail:
            return outcome(False, "BAD_ARG " + detail)
        tid = fields.pop("id")
        if not fields:
            return outcome(False, "BAD_ARG empty")
        task = self.registry.get(tid)
        if task is None:
            return outcome(False, "NOT_FOUND " + tid)
        merged = Task(tid, fields.get("pri", task.pri), fields.get("dur", task.dur),
                      fields.get("due", task.due), fields.get("tag", task.tag))
        detail = domain.check_invariants(merged)
        if detail:
            return outcome(False, "BAD_ARG " + detail)
        self._mutate()
        self.registry.replace(merged)
        return outcome(True, lines=["OK UPDATE %s score=%d" % (tid, merged.score())])

    def remove(self, values):
        fields, detail = decode(values, ("id",))
        if detail:
            return outcome(False, "BAD_ARG " + detail)
        tid = fields["id"]
        task = self.registry.get(tid)
        if task is None:
            return outcome(False, "NOT_FOUND " + tid)
        self._mutate()
        self.registry.delete(tid)
        return outcome(True, lines=["OK REMOVE %s remaining=%d" % (tid, self.registry.size())])

    def plan(self, values):
        decoded = lexer.parse_int(values.get("budget"), 5, 2400, "budget")
        if not decoded.ok():
            return outcome(False, "BAD_ARG " + decoded.error)
        budget = decoded.value
        remaining = budget
        used = 0
        skipped = 0
        start = 0
        lines = []
        ranked = sorted(self.registry.all_tasks(), key=lambda task: task.key())
        for task in ranked:
            if task.dur > remaining:
                skipped += 1
                continue
            lines.append("SLOT %s start=%d end=%d pri=%d" % (task.tid, start, start + task.dur, task.pri))
            start += task.dur
            used += task.dur
            remaining -= task.dur
        util = (used * 10000) // budget if budget else 0
        header = "PLAN budget=%d used=%d skipped=%d util=%d" % (budget, used, skipped, util)
        return outcome(True, lines=[header] + lines + ["END used=%d" % used])

    def rollback(self, values):
        decoded = lexer.parse_int(values.get("steps"), 1, JournalLog.LIMIT, "steps")
        if not decoded.ok():
            return outcome(False, "BAD_ARG " + decoded.error)
        steps = decoded.value
        restored = self.journal.rollback(steps)
        if restored is None:
            detail = "ROLLBACK_RANGE steps=%d avail=%d" % (steps, self.journal.depth())
            return outcome(False, detail)
        tasks, revision = restored
        self.registry.restore(tasks)
        self.revision = revision
        return outcome(True, lines=["OK ROLLBACK %d rev=%d" % (steps, self.revision)])
