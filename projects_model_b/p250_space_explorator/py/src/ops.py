"""Stateful catalogue operations: register, update, remove, probe, quiz."""

import metrics
from domain import build_body, decode_field, decode_field_value
from journal import ADD, DELETE, MODIFY
from lexer import FieldError, decode_id, decode_int


class OperationEngine:
    """Coordinates the registry and journal behind a command facade."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a new body from six validated tokens."""
        if len(tokens) != 6:
            return ["ERR SYNTAX"]
        try:
            body = build_body(tokens)
        except ValueError as exc:
            return [str(exc)]
        except FieldError as exc:
            return [exc.code]
        if not self.registry.add(body):
            return ["ERR DUP_ID"]
        self.journal.record(ADD, body.body_id, None, body)
        return ["OK REGISTERED %s %d" % (body.body_id, self.registry.count())]

    def update(self, tokens):
        """Replace one mutable field on an existing body."""
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        try:
            body_id = decode_id(tokens[0])
        except FieldError as exc:
            return [exc.code]
        current = self.registry.get(body_id)
        if current is None:
            return ["ERR NOT_FOUND"]
        try:
            field = decode_field(tokens[1])
        except ValueError:
            return ["ERR BAD_FIELD"]
        try:
            value = decode_field_value(field, tokens[2])
        except FieldError as exc:
            return [exc.code]
        updated = current.copy_with(field, value)
        self.registry.replace(updated)
        self.journal.record(MODIFY, body_id, current, updated)
        rendered = value if isinstance(value, str) else str(value)
        return ["OK UPDATED %s %s=%s" % (body_id, field, rendered)]

    def remove(self, tokens):
        """Delete one body, journaling the removed snapshot."""
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        try:
            body_id = decode_id(tokens[0])
        except FieldError as exc:
            return [exc.code]
        body = self.registry.remove(body_id)
        if body is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(DELETE, body_id, body, None)
        return ["OK REMOVED %s %d" % (body_id, self.registry.count())]

    def probe(self, tokens):
        """Emit one detail line per requested identifier."""
        if len(tokens) < 1:
            return ["ERR SYNTAX"]
        if len(tokens) > 4:
            return ["ERR BAD_ARG"]
        lines = []
        for raw in tokens:
            try:
                body_id = decode_id(raw)
            except FieldError:
                lines.append("ERR BAD_ID")
                continue
            body = self.registry.get(body_id)
            if body is None:
                lines.append("ERR NOT_FOUND %s" % body_id)
            else:
                lines.append(body.line())
        return lines

    def quiz(self, tokens):
        """Score a quiz attempt into basis points and a grade band."""
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        try:
            body_id = decode_id(tokens[0])
            hits = decode_int(tokens[1], 0, 1000)
            total = decode_int(tokens[2], 1, 1000)
        except FieldError as exc:
            return [exc.code]
        if hits > total:
            return ["ERR BAD_ARG"]
        if self.registry.get(body_id) is None:
            return ["ERR NOT_FOUND"]
        bp = (hits * 10000 + total // 2) // total
        grade = metrics.grade_for(bp)
        return ["QUIZ %s %d %s" % (body_id, bp, grade)]

    def rollback(self, tokens):
        """Undo a number of journal revisions."""
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        try:
            steps = decode_int(tokens[0], 1, 100)
        except FieldError as exc:
            return [exc.code]
        remaining = self.journal.rollback(self.registry, steps)
        if remaining is None:
            return ["ERR EMPTY"]
        return ["OK ROLLBACK %d %d" % (remaining, self.registry.count())]

    def report(self, tokens):
        """Emit the aggregate catalogue report line."""
        if len(tokens) != 0:
            return ["ERR SYNTAX"]
        return [metrics.render_report(self.registry)]

    def inspect(self, tokens):
        """Emit body detail plus history depth and ranking score."""
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        try:
            body_id = decode_id(tokens[0])
        except FieldError as exc:
            return [exc.code]
        body = self.registry.get(body_id)
        if body is None:
            return ["ERR NOT_FOUND"]
        return [
            body.line(),
            "HIST %d" % self.journal.revisions_for(body_id),
            "SCORE %d" % body.score(),
        ]
