"""Stateful mutation engine with capacity policy and journaled rollback."""

import domain
import lexer
from registry import Registry


class OperationEngine:
    """Applies validated state changes; rejected commands never mutate."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        """Create one scheduled entity from decoded key=value pairs."""
        code = self._keys(pairs, domain.REQUIRED, domain.OPTIONAL)
        if code != "OK":
            return code, []
        entry_id = pairs["id"]
        if not lexer.valid_id(entry_id) or not lexer.valid_name(pairs["name"]):
            return "E_SYNTAX", []
        values = {
            "id": entry_id, "kind": pairs["kind"], "name": pairs["name"],
            "cycle": pairs["cycle"], "month": 0, "status": domain.STATUS_ACTIVE,
            }
        for key in ("amount", "day"):
            code, values[key] = lexer.decode_int(pairs[key])
            if code != "OK":
                return code, []
        for key in ("month",):
            if key in pairs:
                code, values[key] = lexer.decode_int(pairs[key])
                if code != "OK":
                    return code, []
        if "status" in pairs:
            values["status"] = pairs["status"]
        code, entry = domain.build_entry(values)
        if code != "OK":
            return code, []
        snapshot = self.registry.snapshot()
        code = self.registry.add(entry)
        if code != "OK":
            return code, []
        self.journal.record(snapshot, "REGISTER", entry_id)
        return "OK", ["OK REGISTER id={} total={}".format(entry_id, self.registry.count())]

    def update(self, pairs):
        """Patch one field atomically after validating the resulting entity."""
        code = self._keys(pairs, ("id", "field", "value"), ())
        if code != "OK":
            return code, []
        entry_id = pairs["id"]
        if not lexer.valid_id(entry_id):
            return "E_SYNTAX", []
        entry = self.registry.get(entry_id)
        if entry is None:
            return "E_NOTFOUND", []
        field = pairs["field"]
        if field not in domain.FIELDS:
            return "E_ARG", []
        raw = pairs["value"]
        if field == "name":
            if not lexer.valid_name(raw):
                return "E_SYNTAX", []
            value = raw
        elif field in ("amount", "day", "month"):
            code, value = lexer.decode_int(raw)
            if code != "OK":
                return code, []
        else:
            value = raw
        code, patched = domain.apply_patch(entry, field, value)
        if code != "OK":
            return code, []
        snapshot = self.registry.snapshot()
        self.registry.replace(patched)
        self.journal.record(snapshot, "UPDATE", entry_id)
        return "OK", ["OK UPDATE id={} field={} value={}".format(entry_id, field, raw)]

    def remove(self, pairs):
        """Delete one entity, journaling the pre-delete snapshot."""
        code = self._keys(pairs, ("id",), ())
        if code != "OK":
            return code, []
        entry_id = pairs["id"]
        if not lexer.valid_id(entry_id):
            return "E_SYNTAX", []
        if not self.registry.contains(entry_id):
            return "E_NOTFOUND", []
        snapshot = self.registry.snapshot()
        self.registry.remove(entry_id)
        self.journal.record(snapshot, "REMOVE", entry_id)
        return "OK", ["OK REMOVE id={} total={}".format(entry_id, self.registry.count())]

    def rollback(self, pairs):
        """Replay back k accepted mutations, restoring the stored snapshot."""
        code = self._keys(pairs, ("n",), ())
        if code != "OK":
            return code, []
        code, steps = lexer.decode_int(pairs["n"])
        if code != "OK":
            return code, []
        if steps < 1:
            return "E_RANGE", []
        if self.journal.depth() == 0:
            return "E_EMPTY", []
        snapshot = self.journal.target(steps)
        if snapshot is None:
            return "E_RANGE", []
        self.registry.restore(snapshot)
        return "OK", ["OK ROLLBACK steps={} total={}".format(steps, self.registry.count())]

    def _keys(self, pairs, required, optional):
        """Enforce the exact key schema for a command."""
        for key in pairs:
            if key not in required and key not in optional:
                return "E_SYNTAX"
        if lexer.missing_keys(pairs, required):
            return "E_ARG"
        return "OK"
