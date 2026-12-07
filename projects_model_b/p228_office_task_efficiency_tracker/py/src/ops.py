"""Stateful mutation operations, policy gates and alert triggers."""
from domain import (ALERT_FLOOR, FOCUS_DEFAULT, Task, alert_for,
                    category_of)
from journal import OP_ADD, OP_DONE, OP_LOG, OP_REMOVE
from lexer import (MAX_INT, ParseError, is_valid_id, optional_int,
                   reject_unknown, require, require_int)

LOG_MAX_MINUTES = 14400


class Outcome:
    """A command result: success flag plus ordered output lines."""

    __slots__ = ("ok", "lines")

    def __init__(self, ok, lines):
        self.ok = ok
        self.lines = lines


def fail(code):
    """Build a single-line failure outcome."""
    return Outcome(False, ["ERR " + code])


class OperationEngine:
    """Applies mutations atomically and journals their undo captures."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _guard(self):
        """Capacity gate shared by every mutation."""
        if self.registry.is_full() or self.journal.is_full():
            raise ParseError("STATE")

    def op_add(self, fields):
        """Register a fresh task."""
        reject_unknown(fields, ("id", "cat", "est", "due"))
        tid = require(fields, "id")
        if not is_valid_id(tid):
            raise ParseError("ARG")
        cat = category_of(require(fields, "cat"))
        if cat is None:
            raise ParseError("ARG")
        est = require_int(fields, "est", 0, MAX_INT)
        due = require_int(fields, "due", 0, MAX_INT)
        self._guard()
        if self.registry.has(tid):
            return fail("DUP")
        task = Task(tid, cat, est, due)
        self.registry.add(task)
        tick = self.journal.push(OP_ADD, tid, task.capture())
        return Outcome(True, ["OK ADD id=%s seq=%d" % (tid, tick)])

    def op_log(self, fields):
        """Record spent minutes and a focus weight for one task."""
        reject_unknown(fields, ("id", "min", "focus"))
        tid = require(fields, "id")
        if not is_valid_id(tid):
            raise ParseError("ARG")
        minutes = require_int(fields, "min", 1, LOG_MAX_MINUTES)
        focus = optional_int(fields, "focus", 0, 10000, FOCUS_DEFAULT)
        self._guard()
        task = self.registry.get(tid)
        if task is None:
            return fail("NOTFOUND")
        if task.status != "open":
            return fail("STATE")
        snapshot = task.capture()
        task.add_time(minutes, focus)
        self.journal.push(OP_LOG, tid, snapshot)
        return Outcome(True, ["OK LOG id=%s spent=%d focus=%d"
                              % (tid, task.spent, task.focus_avg())])

    def op_done(self, fields):
        """Complete a task, scoring it and emitting at most one alert."""
        reject_unknown(fields, ("id",))
        tid = require(fields, "id")
        if not is_valid_id(tid):
            raise ParseError("ARG")
        self._guard()
        task = self.registry.get(tid)
        if task is None:
            return fail("NOTFOUND")
        if task.status != "open":
            return fail("STATE")
        snapshot = task.capture()
        tick = self.journal.push(OP_DONE, tid, snapshot)
        task.status = "done"
        task.done_at = tick
        self.registry.completed += 1
        lines = ["OK DONE id=%s at=%d score=%d"
                 % (tid, tick, task.score())]
        alert = alert_for(task)
        if alert is not None:
            lines.append(alert)
        return Outcome(True, lines)

    def op_remove(self, fields):
        """Delete a tracked task."""
        reject_unknown(fields, ("id",))
        tid = require(fields, "id")
        if not is_valid_id(tid):
            raise ParseError("ARG")
        self._guard()
        task = self.registry.get(tid)
        if task is None:
            return fail("NOTFOUND")
        snapshot = task.capture()
        self.registry.remove(tid)
        self.journal.push(OP_REMOVE, tid, snapshot)
        return Outcome(True, ["OK REMOVE id=%s" % tid])

    def op_rollback(self, fields):
        """Replay the last n journalled mutations in reverse order."""
        reject_unknown(fields, ("n",))
        steps = require_int(fields, "n", 1, MAX_INT)
        if self.journal.size() == 0:
            return fail("EMPTY")
        if steps > self.journal.size():
            return fail("RANGE")
        applied = self.journal.rollback(self.registry, steps)
        return Outcome(True, ["OK ROLLBACK steps=%d seq=%d"
                              % (applied, self.journal.now)])
