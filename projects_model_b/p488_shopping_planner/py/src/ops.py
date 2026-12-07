"""Stateful shopping operations and policy validation."""

from domain import PRIORITY_MAX, build_item, require_id, update_item
from lexer import LexError, allowed_keys, decode_int, field_token


class OperationEngine:
    """Mutating commands, budget routing, and read-side filters."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def add(self, pairs):
        item = build_item(pairs)
        if self.registry.has(item.id):
            raise LexError("DUP")
        self.journal.record(self.registry.snapshot())
        self.registry.add(item)
        return ["OK ADD id={} size={}".format(item.id, self.registry.size())]

    def update(self, pairs):
        allowed_keys(pairs, ("id", "qty", "cents", "priority"))
        item_id = require_id(pairs)
        current = self.registry.get(item_id)
        changed = update_item(current, pairs)
        self.journal.record(self.registry.snapshot())
        self.registry.put(changed)
        return ["OK UPDATE id={} size={}".format(item_id, self.registry.size())]

    def remove(self, pairs):
        allowed_keys(pairs, ("id",))
        item_id = require_id(pairs)
        self.registry.get(item_id)
        self.journal.record(self.registry.snapshot())
        self.registry.remove(item_id)
        return ["OK REMOVE id={} size={}".format(item_id, self.registry.size())]

    def plan(self, pairs):
        from search import plan_candidates
        allowed_keys(pairs, ("budget",))
        budget = decode_int(pairs, "budget", 0)
        if budget < 0 or budget > 1000000:
            raise LexError("ARG")
        selected, spend, value = plan_candidates(self.registry.rows(), budget)
        ids = ",".join(item.id for item in selected) if selected else "-"
        return ["PLAN count={} spend={} value={} ids={}".format(
            len(selected), spend, value, ids
        )]

    def filter(self, pairs):
        from search import filter_items
        allowed_keys(pairs, ("cat", "minp", "maxp"))
        cat = field_token(pairs, "cat") if "cat" in pairs else None
        low = decode_int(pairs, "minp", 0)
        high = decode_int(pairs, "maxp", PRIORITY_MAX)
        if low < 0 or high > PRIORITY_MAX or low > high:
            raise LexError("ARG")
        rows = filter_items(self.registry.rows(), cat, low, high)
        spend = sum(item.spend() for item in rows)
        value = sum(item.value() for item in rows)
        lines = ["FILTER count={} spend={} value={}".format(
            len(rows), spend, value
        )]
        for item in rows:
            lines.append(
                "ITEM id={} cat={} qty={} cents={} priority={}".format(
                    item.id, item.cat, item.qty, item.cents, item.priority
                )
            )
        return lines

    def report(self):
        from metrics import report_lines
        return report_lines(self.registry)

    def rollback(self, pairs):
        allowed_keys(pairs, ("steps",))
        steps = decode_int(pairs, "steps", 1)
        if steps < 1 or steps > 32:
            raise LexError("ARG")
        restored, applied = self.journal.rollback(self.registry.snapshot(), steps)
        self.registry.restore(restored)
        return ["ROLLBACK steps={} size={}".format(applied, self.journal.size())]
