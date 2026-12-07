"""Transactional operation engine for contracts and mission policy."""
from domain import NEUTRALIZED, apply_patch, clone_target, make_target
from journal import JournalLog
from lexer import LexError, parse_choice, parse_id, parse_signed, parse_uint, parse_zone, validate_keys
from registry import Registry


class OperationEngine:
    """Owns registry mutations, policy alerts and the undo journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, tokens):
        """Create one ACTIVE target and journal its insertion."""
        validate_keys(tokens, {"id", "zone", "threat", "stealth", "bounty"},
                      {"id", "zone", "threat", "stealth", "bounty"})
        ident = parse_id(tokens["id"])
        if self.registry.has(ident):
            raise LexError("EXISTS")
        target = make_target(ident, parse_zone(tokens["zone"]),
                             parse_uint(tokens["threat"], 0, 1000),
                             parse_uint(tokens["stealth"], 0, 1000),
                             parse_uint(tokens["bounty"], 1, 999999))
        self.registry.add(target)
        self.journal.record(ident, "REGISTER", None, clone_target(target))
        return [f"OK REGISTER id={ident} count={self.registry.count()}"]

    def update(self, tokens):
        """Apply an atomic patch, then emit threshold alerts."""
        validate_keys(tokens, {"id"}, {"id", "threat", "stealth", "bounty", "status"})
        ident = parse_id(tokens["id"])
        before = self.registry.get(ident)
        if before is None:
            raise LexError("NOTFOUND")
        patch_keys = [key for key in ("threat", "stealth", "bounty", "status") if key in tokens]
        if not patch_keys:
            raise LexError("ARG")
        bounds = {"threat": (-1000, 1000), "stealth": (-1000, 1000), "bounty": (-999998, 999998)}
        deltas = {key: parse_signed(tokens[key], *bounds[key]) if key in tokens else 0
                  for key in ("threat", "stealth", "bounty")}
        status = parse_choice(tokens["status"], {"ACTIVE", "NEUTRALIZED", "EVADED"}) if "status" in tokens else None
        after = apply_patch(before, deltas["threat"], deltas["stealth"], deltas["bounty"], status)
        self.registry.put(after)
        self.journal.record(ident, "UPDATE", clone_target(before), clone_target(after))
        lines = [f"OK UPDATE id={ident} threat={after.threat} stealth={after.stealth} "
                 f"bounty={after.bounty} status={after.status}"]
        if after.threat >= 800:
            lines.append(f"ALERT HIGH_THREAT id={ident} threat={after.threat}")
        if after.stealth >= 900:
            lines.append(f"ALERT GHOST_PROTOCOL id={ident} stealth={after.stealth}")
        return lines

    def remove(self, tokens):
        """Delete an entity while preserving enough data for undo."""
        validate_keys(tokens, {"id"}, {"id"})
        ident = parse_id(tokens["id"])
        before = self.registry.get(ident)
        if before is None:
            raise LexError("NOTFOUND")
        self.registry.remove(ident)
        self.journal.record(ident, "REMOVE", clone_target(before), None)
        return [f"OK REMOVE id={ident} count={self.registry.count()}"]

    def rollback(self, tokens):
        """Replay inverse snapshots for the last N successful mutations."""
        validate_keys(tokens, {"steps"}, {"steps"})
        steps = parse_uint(tokens["steps"], 1, 100)
        if self.journal.depth() == 0:
            raise LexError("EMPTY")
        if steps > self.journal.depth():
            raise LexError("RANGE")
        removed = self.journal.take(steps)
        for entry in reversed(removed):
            if entry.before is None:
                self.registry.remove(entry.ident)
            else:
                self.registry.put(clone_target(entry.before))
        return [f"OK ROLLBACK steps={steps} undone={len(removed)} "
                f"count={self.registry.count()} journal={self.journal.depth()}"]
