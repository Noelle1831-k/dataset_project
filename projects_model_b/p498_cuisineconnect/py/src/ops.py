"""Stateful mutation commands and scheduling policy."""
from domain import DomainError, build_dish, build_order, modify_order, total_of
from lexer import parse_choice, parse_csv, parse_int, reject_unknown


class OperationEngine:
    """Apply validated commands while journaling every successful mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        reject_unknown(args, {"id", "rest", "price", "prep", "tags"})
        dish = build_dish(
            args.get("id", ""), args.get("rest", ""),
            parse_int(args, "price", 0, 1000000, True),
            parse_int(args, "prep", 0, 240, True),
            parse_csv(args, "tags"),
        )
        if dish.did in self.registry.dishes:
            raise DomainError("DUP_ID")
        self.journal.record("REGISTER", self.registry.export())
        self.registry.add_dish(dish)
        return ["OK REGISTER id=" + dish.did]

    def order(self, args):
        reject_unknown(args, {"id", "dish", "qty", "mode", "slot", "note"})
        dish = self.registry.get_dish(args.get("dish", ""))
        order = build_order(
            args.get("id", ""), dish,
            parse_int(args, "qty", 1, 9, False, 1),
            parse_choice(args, "mode", ("delivery", "pickup"), "delivery"),
            parse_int(args, "slot", 0, 1440, True),
            args.get("note", "-"),
        )
        if order.oid in self.registry.orders:
            raise DomainError("DUP_ID")
        self.journal.record("ORDER", self.registry.export())
        self.registry.add_order(order)
        return ["OK ORDER id=" + order.oid + " total=" + str(total_of(order, dish))]

    def modify(self, args):
        reject_unknown(args, {"id", "qty", "mode", "slot", "note"})
        if not any(key in args for key in ("qty", "mode", "slot", "note")):
            raise DomainError("NO_CHANGE")
        order = self.registry.get_order(args.get("id", ""))
        dish = self.registry.get_dish(order.did)
        updated = modify_order(
            order, dish,
            parse_int(args, "qty", 1, 9, False, order.qty),
            parse_choice(args, "mode", ("delivery", "pickup"), order.mode),
            parse_int(args, "slot", 0, 1440, False, order.slot),
            args.get("note", order.note),
        )
        self.journal.record("MODIFY", self.registry.export())
        self.registry.put_order(updated)
        return ["OK MODIFY id=" + updated.oid + " total=" + str(total_of(updated, dish))]

    def cancel(self, args):
        reject_unknown(args, {"id"})
        order = self.registry.get_order(args.get("id", ""))
        if order.status != "active":
            raise DomainError("NOT_ACTIVE")
        self.journal.record("CANCEL", self.registry.export())
        from dataclasses import replace
        self.registry.put_order(replace(order, status="cancelled"))
        return ["OK CANCEL id=" + order.oid]

    def rollback(self, args):
        reject_unknown(args, {"steps"})
        steps = parse_int(args, "steps", 1, 9, True)
        _, state = self.journal.rollback(steps)
        self.registry.restore(state)
        return ["OK ROLLBACK steps=" + str(steps) + " state=RESTORED"]
