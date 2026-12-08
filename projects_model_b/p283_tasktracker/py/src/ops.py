"""Stateful task operations and scheduling policy."""
from domain import (MAX_DURATION, MAX_MINUTE, MAX_PRIORITY, MAX_PROGRESS,
                    MIN_DURATION, MIN_PRIORITY, MIN_PROGRESS, build_task,
                    clone_task, overlaps, task_end, valid_atom, validate_task)
from lexer import parse_pair, parse_uint


class OperationEngine:
    """Apply validated mutations and maintain rollback history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, words):
        """Handle REGISTER id title priority duration start."""
        if len(words) != 5:
            return "SYNTAX", None
        ident, title = words[0], words[1]
        priority, err1 = parse_uint(words[2], MIN_PRIORITY, MAX_PRIORITY)
        duration, err2 = parse_uint(words[3], MIN_DURATION, MAX_DURATION)
        start, err3 = parse_uint(words[4], 0, MAX_MINUTE)
        error = err1 or err2 or err3
        if error is not None:
            return error, None
        if not valid_atom(ident, 16) or not valid_atom(title, 24):
            return "SYNTAX", None
        if start + duration > MAX_MINUTE:
            return "RANGE", None
        task = build_task(ident, title, priority, duration, start)
        if task.id in self.registry.tasks:
            return "DUPLICATE", None
        if self._conflict(task, None):
            return "CONFLICT", None
        self.journal.push(self.registry.snapshot())
        self.registry.add(task)
        return None, "OK REGISTERED " + ident

    def update(self, ident, pairs):
        """Handle UPDATE with an atomic multi-field candidate."""
        if len(pairs) == 0:
            return "SYNTAX", None
        current = self.registry.get(ident)
        if current is None:
            return "NOT_FOUND", None
        candidate = clone_task(current)
        seen = set()
        for token in pairs:
            decoded = parse_pair(token)
            if decoded is None:
                return "SYNTAX", None
            key, raw = decoded
            if key in seen:
                return "SYNTAX", None
            seen.add(key)
            if key == "progress":
                value, error = parse_uint(raw, MIN_PROGRESS, MAX_PROGRESS)
                if error is None:
                    candidate.progress = value
            elif key == "priority":
                value, error = parse_uint(raw, MIN_PRIORITY, MAX_PRIORITY)
                if error is None:
                    candidate.priority = value
            elif key == "duration":
                value, error = parse_uint(raw, MIN_DURATION, MAX_DURATION)
                if error is None:
                    candidate.duration = value
            elif key == "start":
                value, error = parse_uint(raw, 0, MAX_MINUTE)
                if error is None:
                    candidate.start = value
            else:
                return "BAD_FIELD", None
            if error is not None:
                return error, None
        error = validate_task(candidate)
        if error is not None:
            return error, None
        if task_end(candidate) > MAX_MINUTE:
            return "RANGE", None
        if self._conflict(candidate, ident):
            return "CONFLICT", None
        self.journal.push(self.registry.snapshot())
        self.registry.replace(candidate)
        return None, "OK UPDATED " + ident

    def remove(self, ident):
        """Handle REMOVE id."""
        if not self.registry.valid_ident(ident):
            return "SYNTAX", None
        current = self.registry.get(ident)
        if current is None:
            return "NOT_FOUND", None
        self.journal.push(self.registry.snapshot())
        self.registry.remove(ident)
        return None, "OK REMOVED " + ident

    def rollback(self, amount):
        """Handle ROLLBACK n, consuming exactly n journal entries."""
        if amount < 1 or amount > 1000:
            return "RANGE", None
        snapshot = self.journal.rollback(amount)
        if snapshot is None:
            return "EMPTY", None
        self.registry.restore(snapshot)
        return None, "OK ROLLEDBACK " + str(amount)

    def _conflict(self, candidate, ignored_id):
        """Check overlap against every other registered task."""
        for other in self.registry.tasks.values():
            if ignored_id is not None and other.id == ignored_id:
                continue
            if overlaps(candidate, other):
                return True
        return False
