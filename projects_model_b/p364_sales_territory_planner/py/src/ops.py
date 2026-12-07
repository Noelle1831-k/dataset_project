"""Stateful territory mutations, policy triggers, and rollback routing."""
from domain import (coverage_label, make_territory, territory_score,
                    update_territory)
from lexer import normalize_code, normalize_rep, parse_int_arg
from journal import JournalLog
from registry import Registry

REGISTER_KEYS = {"id", "region", "segment", "product", "quota", "rep",
                 "revenue", "customers", "share"}
UPDATE_KEYS = {"quota", "revenue", "customers", "share", "rep"}
ROLLBACK_KEYS = {"n"}


class OperationEngine:
    """Apply validated domain mutations and emit deterministic responses."""

    def __init__(self, registry=None):
        self.registry = registry if registry is not None else Registry()
        self.journal = JournalLog()

    def _status_line(self, verb, tid):
        """Render the shared score/coverage mutation response."""
        entity = self.registry.get(tid)
        score = territory_score(entity)
        return f"OK {verb} ID={tid} SCORE={score} COVERAGE={coverage_label(score)}"

    def register(self, pairs):
        """Create a territory and record its pre-change snapshot."""
        required = ("id", "region", "segment", "product", "quota", "rep")
        if any(key not in pairs for key in required):
            raise ValueError("ARG")
        tid = normalize_code(pairs["id"])
        region = normalize_code(pairs["region"])
        segment = normalize_code(pairs["segment"])
        product = normalize_code(pairs["product"])
        rep = normalize_rep(pairs["rep"])
        quota = parse_int_arg(pairs["quota"], 0, 10**9)
        revenue = parse_int_arg(pairs.get("revenue", "0"), 0, 10**9)
        customers = parse_int_arg(pairs.get("customers", "0"), 0, 10**9)
        share = parse_int_arg(pairs.get("share", "0"), 0, 10000)
        if self.registry.has(tid):
            raise ValueError("DUP")
        entity = make_territory(tid, region, segment, product, quota, rep,
                                revenue, customers, share)
        self.journal.record(self.registry, "REGISTER", tid)
        self.registry.add(entity)
        return self._status_line("REGISTER", tid)

    def update(self, pairs):
        """Apply one command's factual changes atomically."""
        if "id" not in pairs:
            raise ValueError("ARG")
        changes = {key: value for key, value in pairs.items() if key != "id"}
        if not changes:
            raise ValueError("ARG")
        tid = normalize_code(pairs["id"])
        entity = self.registry.get(tid)
        parsed = {}
        for key, raw in changes.items():
            if key in {"quota", "revenue", "customers"}:
                parsed[key] = parse_int_arg(raw, 0, 10**9)
            elif key == "share":
                parsed[key] = parse_int_arg(raw, 0, 10000)
            elif key == "rep":
                parsed[key] = normalize_rep(raw)
        updated = update_territory(entity, parsed)
        self.journal.record(self.registry, "UPDATE", tid)
        self.registry.replace(updated)
        return self._status_line("UPDATE", tid)

    def remove(self, pairs):
        """Remove exactly one active territory."""
        if set(pairs) != {"id"}:
            raise ValueError("ARG")
        tid = normalize_code(pairs["id"])
        self.registry.get(tid)
        self.journal.record(self.registry, "REMOVE", tid)
        self.registry.remove(tid)
        return f"OK REMOVE ID={tid}"

    def rollback(self, pairs):
        """Replay a bounded number of pre-change snapshots."""
        steps = parse_int_arg(pairs.get("n", "1"), 1, 1000)
        if not self.journal.undo(self.registry, steps):
            raise ValueError("EMPTY")
        return f"OK ROLLBACK N={steps}"

    def history_depth(self):
        """Expose retained transaction count for reports."""
        return self.journal.depth()
