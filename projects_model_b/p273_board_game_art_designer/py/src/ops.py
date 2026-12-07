"""Stateful art-ledger operations, policies, and alert accounting."""
from domain import DomainError, alert_weight, apply_update, build_asset, canonical, snapshot
from lexer import decode_int, validate_id

REGISTER_KEYS = {"id", "kind", "palette", "complexity", "score", "status"}
UPDATE_KEYS = {"id", "palette", "complexity", "score", "status"}
ROLLBACK_KEYS = {"id", "steps"}


def only_keys(fields, allowed):
    """Reject unknown fields before any state change."""
    if any(key not in allowed for key in fields):
        raise DomainError("BAD_ARG")


def require_id(fields):
    """Read and canonicalize the mandatory id field."""
    ident = validate_id(fields.get("id"))
    if ident is None:
        raise DomainError("BAD_ARG")
    return ident


def as_int(fields, key, low, high):
    """Decode one bounded integer field."""
    value = decode_int(fields[key])
    if value is None or value < low or value > high:
        raise DomainError("BAD_ARG")
    return value


class OperationEngine:
    """Coordinates registry mutations with journal snapshots and alerts."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a fresh asset and journal its prior absence."""
        only_keys(fields, REGISTER_KEYS)
        ident = require_id(fields)
        for key in ("kind", "palette", "complexity", "score"):
            if key not in fields:
                raise DomainError("BAD_ARG")
        cooked = {
            "kind": canonical(fields["kind"].upper(), ("BOARD", "CARD", "TOKEN", "TILE", "DIE"), "kind"),
            "palette": as_int(fields, "palette", 0, 255),
            "complexity": as_int(fields, "complexity", 1, 100),
            "score": as_int(fields, "score", 0, 1000),
        }
        if "status" in fields:
            cooked["status"] = fields["status"].upper()
        if self.registry.get(ident) is not None:
            raise DomainError("CONFLICT")
        asset = build_asset(ident, cooked)
        self.journal.record(ident, False, None)
        self.registry.add(asset)
        self.registry.alerts += alert_weight(asset)
        return [f"OK REGISTER id={ident} rev={asset.rev}"]

    def update(self, fields):
        """Apply a validated revision and retain the previous snapshot."""
        only_keys(fields, UPDATE_KEYS)
        ident = require_id(fields)
        if set(fields) == {"id"}:
            raise DomainError("BAD_ARG")
        asset = self.registry.require(ident)
        cooked = {}
        if "palette" in fields:
            cooked["palette"] = as_int(fields, "palette", 0, 255)
        if "complexity" in fields:
            cooked["complexity"] = as_int(fields, "complexity", 1, 100)
        if "score" in fields:
            cooked["score"] = as_int(fields, "score", 0, 1000)
        if "status" in fields:
            cooked["status"] = fields["status"].upper()
        updated = apply_update(asset, cooked)
        self.journal.record(ident, True, snapshot(asset))
        self.registry.put(updated)
        self.registry.alerts += alert_weight(updated)
        return [f"OK UPDATE id={ident} rev={updated.rev}"]

    def remove(self, fields):
        """Delete an asset while retaining a restore point."""
        only_keys(fields, {"id"})
        ident = require_id(fields)
        asset = self.registry.require(ident)
        self.journal.record(ident, True, snapshot(asset))
        self.registry.remove(ident)
        return [f"OK REMOVE id={ident}"]

    def rollback(self, fields):
        """Restore the last revision of one asset atomically."""
        only_keys(fields, ROLLBACK_KEYS)
        ident = require_id(fields)
        steps = as_int(fields, "steps", 1, 8) if "steps" in fields else 1
        if not self.journal.rollback(ident, steps, self.registry):
            raise DomainError("EMPTY")
        return [f"OK ROLLBACK id={ident} steps={steps}"]

    def inspect(self, fields):
        """Return one live asset for command dispatch."""
        only_keys(fields, {"id"})
        return self.registry.require(require_id(fields))
