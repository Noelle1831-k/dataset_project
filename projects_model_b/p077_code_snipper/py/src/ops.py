"""Stateful CRUD policy, validation gates, and rollback orchestration."""

from domain import MAX_ID, apply_update, build_snippet
from lexer import CliError, get_int, reject_unknown, require_fields


class OperationEngine:
    """Execute state-changing commands against a repository and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        reject_unknown(fields, ("id", "lang", "title", "tags", "lines", "quality"))
        require_fields(fields, ("id", "lang", "title", "tags", "lines", "quality"))
        ident = get_int(fields, "id", 1, MAX_ID)
        if self.registry.contains(ident):
            raise CliError("DUP_ID")
        snippet = build_snippet(fields, ident)
        self.journal.record(ident, None)
        self.registry.put(snippet)
        return f"REGISTERED id={ident} quality={snippet.quality}"

    def update(self, fields):
        require_fields(fields, ("id",))
        ident = get_int(fields, "id", 1, MAX_ID)
        old = self.registry.get(ident)
        if old is None:
            raise CliError("NOT_FOUND")
        changes = {key: value for key, value in fields.items() if key != "id"}
        if not changes:
            raise CliError("BAD_ARG")
        fresh = apply_update(old, changes)
        self.journal.record(ident, old)
        self.registry.replace(old, fresh)
        return f"UPDATED id={ident} quality={fresh.quality}"

    def remove(self, fields):
        reject_unknown(fields, ("id",))
        require_fields(fields, ("id",))
        ident = get_int(fields, "id", 1, MAX_ID)
        old = self.registry.get(ident)
        if old is None:
            raise CliError("NOT_FOUND")
        self.journal.record(ident, old)
        self.registry.remove(ident)
        return f"REMOVED id={ident}"

    def rollback(self, fields):
        reject_unknown(fields, ("steps",))
        require_fields(fields, ("steps",))
        steps = get_int(fields, "steps", 0, 4096)
        entries = self.journal.take(steps)
        if entries is None:
            raise CliError("EMPTY")
        for entry in entries:
            self.registry.restore(entry.ident, entry.snippet)
        return f"ROLLBACK restored={len(entries)}"
