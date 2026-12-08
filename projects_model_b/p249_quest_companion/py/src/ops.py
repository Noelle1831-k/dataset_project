"""Stateful registration, update, and rollback policy operations."""

from dataclasses import replace

from domain import ACTIVE, CATEGORIES, COMPLETE, DomainError, Quest, canonical_status, validate_quest
from lexer import LexError, decode_nonnegative, split_tags, valid_token


ALLOWED_REGISTER = {"id", "name", "category", "difficulty", "objectives", "tags"}
ALLOWED_UPDATE = {"id", "done", "status"}


def require_only(fields, allowed):
    """Reject keys that are not part of a command's public schema."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")


def require_fields(fields, names):
    """Reject a request that omits a mandatory field."""
    for name in names:
        if name not in fields:
            raise LexError("ARG")


class OperationEngine:
    """Applies validated commands against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a quest and its first checkpoint."""
        require_only(fields, ALLOWED_REGISTER)
        require_fields(fields, ("id", "name", "category", "difficulty", "objectives"))
        quest_id = fields["id"]
        name = fields["name"]
        if not valid_token(quest_id, 24):
            raise LexError("ID")
        if not valid_token(name, 32, allow_dot=True):
            raise LexError("ID")
        category = fields["category"].upper()
        if category not in CATEGORIES:
            raise LexError("ENUM")
        difficulty = decode_nonnegative(fields["difficulty"])
        objectives = decode_nonnegative(fields["objectives"])
        if not (1 <= difficulty <= 5 and 1 <= objectives <= 20):
            raise LexError("RANGE")
        tags = split_tags(fields["tags"]) if "tags" in fields else ()
        if self.registry.has(quest_id):
            raise LexError("EXISTS")
        quest = Quest(quest_id, name, category, difficulty, objectives, 0, ACTIVE, tags)
        validate_quest(quest)
        self.registry.insert(quest)
        self.journal.record(quest)
        return quest

    def update(self, fields):
        """Change progress and/or an explicit status, then checkpoint it."""
        require_only(fields, ALLOWED_UPDATE)
        require_fields(fields, ("id",))
        if "done" not in fields and "status" not in fields:
            raise LexError("ARG")
        quest_id = fields["id"]
        if not valid_token(quest_id, 24):
            raise LexError("ID")
        current = self.registry.get(quest_id)
        if current is None:
            raise LexError("NOT_FOUND")
        if "done" in fields:
            done = decode_nonnegative(fields["done"])
            if not (0 <= done <= current.objectives):
                raise LexError("RANGE")
        else:
            done = current.done
        requested = None
        if "status" in fields:
            requested = fields["status"].upper()
            if requested not in ("ACTIVE", "PAUSED", "COMPLETE"):
                raise LexError("ENUM")
        elif current.status != COMPLETE:
            requested = current.status
        status = canonical_status(done, current.objectives, requested)
        updated = replace(current, done=done, status=status)
        validate_quest(updated)
        self.registry.replace(updated)
        self.journal.record(updated)
        return updated

    def rollback(self, fields):
        """Replay a prior checkpoint while retaining earlier history."""
        require_only(fields, {"id", "steps"})
        require_fields(fields, ("id", "steps"))
        quest_id = fields["id"]
        if not valid_token(quest_id, 24):
            raise LexError("ID")
        steps = decode_nonnegative(fields["steps"])
        if steps <= 0:
            raise LexError("RANGE")
        if self.registry.get(quest_id) is None:
            raise LexError("NOT_FOUND")
        restored = self.journal.rollback(quest_id, steps)
        self.registry.replace(restored)
        return restored, steps
