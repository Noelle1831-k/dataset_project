"""Stateful traffic operations, validation policy, and inverse replay."""

from dataclasses import replace

from domain import (Asset, DomainError, ZONES, build_asset, congestion_level,
                    revise_asset, utilization)
from journal import JournalLog
from lexer import decode_id, decode_uint, reject_extra, require
from registry import Registry


class OperationEngine:
    """Coordinates registry mutations with the rollback journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def apply(self, verb, fields):
        """Dispatch one validated mutation command and return output lines."""
        if verb == "INIT":
            return self.do_init(fields)
        if verb == "ADD":
            return self.do_add(fields)
        if verb == "UPDATE":
            return self.do_update(fields)
        if verb == "REMOVE":
            return self.do_remove(fields)
        if verb == "ROLLBACK":
            return self.do_rollback(fields)
        raise DomainError("UNKNOWN")

    def do_init(self, fields):
        reject_extra(fields, {"cap", "mode"})
        cap = decode_uint(fields.get("cap", "100"), 1000)
        mode = fields.get("mode", "balanced")
        if cap < 1 or mode not in ("balanced", "priority"):
            raise DomainError("ARG")
        try:
            self.registry.configure(cap, mode)
        except ValueError:
            raise DomainError("ARG")
        self.journal.clear()
        return ["OK INIT cap=%d mode=%s" % (cap, mode)]

    def do_add(self, fields):
        reject_extra(fields, {"id", "kind", "zone", "flow", "capacity"})
        ident = decode_id(require(fields, "id"))
        if self.registry.find(ident) is not None:
            raise DomainError("DUPLICATE")
        if self.registry.count() >= self.registry.cap:
            raise DomainError("CAPACITY")
        kind = require(fields, "kind")
        zone = require(fields, "zone")
        flow = decode_uint(require(fields, "flow"))
        capacity = decode_uint(require(fields, "capacity"))
        asset = build_asset(ident, kind, zone, flow, capacity)
        self.registry.insert(asset)
        self.registry.tick += 1
        self.journal.record_add(ident)
        util = utilization(asset)
        return ["OK ADD id=%s util=%d level=%s" %
                (ident, util, congestion_level(util))]

    def do_update(self, fields):
        reject_extra(fields, {"id", "flow", "capacity", "zone"})
        ident = decode_id(require(fields, "id"))
        asset = self.registry.find(ident)
        if asset is None:
            raise DomainError("NOT_FOUND")
        if not any(key in fields for key in ("flow", "capacity", "zone")):
            raise DomainError("ARG")
        flow = decode_uint(fields["flow"]) if "flow" in fields else None
        capacity = decode_uint(fields["capacity"]) if "capacity" in fields else None
        zone = fields.get("zone")
        if zone is not None and zone not in ZONES:
            raise DomainError("ARG")
        old = replace(asset)
        revised = revise_asset(asset, flow, capacity, zone)
        self.journal.record_update(old)
        self.registry.tick += 1
        util = utilization(revised)
        return ["OK UPDATE id=%s util=%d level=%s" %
                (ident, util, congestion_level(util))]

    def do_remove(self, fields):
        reject_extra(fields, {"id"})
        ident = decode_id(require(fields, "id"))
        asset = self.registry.remove(ident)
        if asset is None:
            raise DomainError("NOT_FOUND")
        self.registry.tick += 1
        self.journal.record_remove(asset)
        return ["OK REMOVE id=%s" % ident]

    def do_rollback(self, fields):
        reject_extra(fields, {"n"})
        count = decode_uint(fields.get("n", "1"), 100)
        if count < 1:
            raise DomainError("ARG")
        taken = self.journal.pop_last(count)
        if taken is None:
            raise DomainError("ROLLBACK")
        for entry in reversed(taken):
            self.replay(entry)
        self.registry.tick = max(0, self.registry.tick - count)
        return ["OK ROLLBACK n=%d tick=%d" % (count, self.registry.tick)]

    def replay(self, entry):
        """Undo one journal entry against the live registry."""
        if entry.op == "add":
            self.registry.remove(entry.ident)
        elif entry.op == "update":
            current = self.registry.find(entry.ident)
            if current is not None:
                current.kind = entry.asset.kind
                current.zone = entry.asset.zone
                current.flow = entry.asset.flow
                current.capacity = entry.asset.capacity
        elif entry.op == "remove":
            self.registry.insert(entry.asset)
