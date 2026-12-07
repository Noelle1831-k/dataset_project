"""Stateful mutation operations and their policy checks."""

from domain import build_element, validate_patch
from journal import JournalLog, restore_into
from lexer import parse_fields, parse_int, valid_id
from registry import Repository


class OperationEngine:
    """Coordinates validated commands against repository and journal."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def register(self, tokens):
        """REGISTER is all-or-nothing and journals on success."""
        fields, error = parse_fields(
            tokens, {"id", "name", "kind", "tag", "weight"}
        )
        if error is not None:
            return [error]
        element, error = build_element(fields)
        if error is not None:
            return [error]
        if not self.repository.add(element):
            return ["ERR EXISTS"]
        self.journal.record(self.repository)
        return ["OK REGISTER " + element.ident]

    def update(self, tokens):
        """UPDATE applies a validated patch to one existing asset."""
        fields, error = parse_fields(
            tokens, {"id", "name", "kind", "tag", "weight"}
        )
        if error is not None:
            return [error]
        ident = fields.get("id")
        if ident is None or not valid_id(ident):
            return ["ERR ARG"]
        target = self.repository.get(ident)
        if target is None:
            return ["ERR NOT_FOUND"]
        patch = {key: value for key, value in fields.items() if key != "id"}
        error = validate_patch(patch)
        if error is not None:
            return [error]
        changes = dict(patch)
        self.repository.replace(target.clone(**changes))
        self.journal.record(self.repository)
        return ["OK UPDATE " + ident]

    def remove(self, tokens):
        """REMOVE deletes an id and records the resulting snapshot."""
        fields, error = parse_fields(tokens, {"id"})
        if error is not None:
            return [error]
        ident = fields.get("id")
        if ident is None or not valid_id(ident):
            return ["ERR ARG"]
        if not self.repository.remove(ident):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.repository)
        return ["OK REMOVE " + ident]

    def rollback(self, tokens):
        """ROLLBACK restores an earlier catalog state."""
        fields, error = parse_fields(tokens, {"n"})
        if error is not None or "n" not in fields:
            return ["ERR ARG"]
        count, error = parse_int(fields["n"], 1, 1000000)
        if error is not None:
            return [error]
        snapshot, error = self.journal.rollback(count)
        if error is not None:
            return [error]
        restore_into(self.repository, snapshot)
        return ["OK ROLLBACK " + str(count)]
