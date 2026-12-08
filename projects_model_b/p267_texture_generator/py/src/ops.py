"""Stateful texture operations, policy rules and journal-driven rollback."""

from domain import apply_fields, build_texture
from journal import JournalLog
from lexer import decode_int, is_ident
from registry import Registry

MUTABLE_FIELDS = ("seed", "scale", "octaves", "contrast", "blend", "tiling")


class OperationEngine:
    """Command handlers that mutate the registry through a journaled policy."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.counts = {"define": 0, "update": 0, "remove": 0, "rollback": 0}

    def _require_id(self, fields):
        """Validate the mandatory identifier argument."""
        if "id" not in fields:
            return None, "SYNTAX"
        if not is_ident(fields["id"]):
            return None, "ARG"
        return fields["id"], None

    def define(self, fields):
        """Create a texture layer, rejecting duplicate identifiers."""
        tid, err = self._require_id(fields)
        if err is not None:
            return err
        if self.registry.has(tid):
            return "DUPLICATE"
        tex, err = build_texture(tid, fields)
        if err is not None:
            return err
        self.journal.push("DEFINE", self.registry.snapshot())
        self.registry.add(tex)
        self.registry.bump("define")
        self.counts["define"] += 1
        return None

    def update(self, fields):
        """Patch a subset of layer parameters in a single journaled step."""
        tid, err = self._require_id(fields)
        if err is not None:
            return err
        patched = [key for key in MUTABLE_FIELDS if key in fields]
        if not patched:
            return "ARG"
        current = self.registry.get(tid)
        if current is None:
            return "NOT_FOUND"
        updated, err = apply_fields(current, fields)
        if err is not None:
            return err
        self.journal.push("UPDATE", self.registry.snapshot())
        self.registry.replace(updated)
        self.registry.bump("update")
        self.counts["update"] += 1
        return None

    def remove(self, fields):
        """Drop a layer after confirming it exists."""
        tid, err = self._require_id(fields)
        if err is not None:
            return err
        if self.registry.get(tid) is None:
            return "NOT_FOUND"
        self.journal.push("REMOVE", self.registry.snapshot())
        self.registry.remove(tid)
        self.registry.bump("remove")
        self.counts["remove"] += 1
        return None

    def rollback(self, fields):
        """Restore the store to the snapshot `steps` mutations behind."""
        if "steps" not in fields:
            return "SYNTAX"
        steps, err = decode_int("steps", fields["steps"])
        if err is not None:
            return err
        if steps > self.journal.depth():
            return "ROLLBACK"
        snapshot = self.journal.rollback(steps)
        if snapshot is None:
            return "ROLLBACK"
        self.registry.restore(snapshot)
        self.counts["rollback"] += 1
        return None

    def history(self):
        """Diagnostic counter block kept in sync with the journal depth."""
        return {
            "depth": self.journal.depth(),
            "define": self.counts["define"],
            "update": self.counts["update"],
            "remove": self.counts["remove"],
            "rollback": self.counts["rollback"],
        }
