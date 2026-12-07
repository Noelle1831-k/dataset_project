"""Stateful domain operations, policy rules and guard clauses."""
from domain import (AMOUNT_MAX, DAY_MAX, DAY_MIN, ID_MAX, ID_MIN,
                    MAX_JOURNAL, Expense, alert_level, status_for, utilization)
from lexer import TokenError, decode_category, decode_int, expect_arity


class OperationEngine:
    """Applies validated mutations and prints canonical OK lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """REGISTER id category cents day."""
        expect_arity(tokens, 5)
        rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID")
        category = decode_category(tokens[2])
        cents = decode_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT")
        day = decode_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY")
        if self.registry.has(rid):
            raise TokenError("DUP_ID")
        self.journal.push("REGISTER", self.registry.snapshot())
        rec = Expense(rid, category, cents, day)
        if not self.registry.insert(rec):
            self.journal.entries.pop()
            raise TokenError("FULL")
        return ["OK REGISTERED id=%d category=%s cents=%d day=%d count=%d"
                % (rid, category, cents, day, self.registry.count())]

    def update(self, tokens):
        """UPDATE id category cents day."""
        expect_arity(tokens, 5)
        rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID")
        category = decode_category(tokens[2])
        cents = decode_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT")
        day = decode_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY")
        if not self.registry.has(rid):
            raise TokenError("NOT_FOUND")
        self.journal.push("UPDATE", self.registry.snapshot())
        self.registry.replace(rid, Expense(rid, category, cents, day))
        return ["OK UPDATED id=%d category=%s cents=%d day=%d count=%d"
                % (rid, category, cents, day, self.registry.count())]

    def remove(self, tokens):
        """REMOVE id."""
        expect_arity(tokens, 2)
        rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID")
        if not self.registry.has(rid):
            raise TokenError("NOT_FOUND")
        self.journal.push("REMOVE", self.registry.snapshot())
        self.registry.remove(rid)
        return ["OK REMOVED id=%d count=%d" % (rid, self.registry.count())]

    def budget(self, tokens):
        """BUDGET category cents."""
        expect_arity(tokens, 3)
        category = decode_category(tokens[1])
        cents = decode_int(tokens[2], 0, AMOUNT_MAX, "BAD_AMOUNT")
        self.journal.push("BUDGET", self.registry.snapshot())
        if not self.registry.set_budget(category, cents):
            self.journal.entries.pop()
            raise TokenError("FULL")
        return ["OK BUDGET category=%s cents=%d" % (category, cents)]

    def rollback(self, tokens):
        """ROLLBACK n."""
        expect_arity(tokens, 2)
        n = decode_int(tokens[1], 1, MAX_JOURNAL, "JOURNAL_RANGE")
        snap = self.journal.rollback(n)
        if snap is None:
            raise TokenError("EMPTY")
        self.registry.restore(snap)
        return ["OK ROLLBACK applied=%d journal=%d" % (n, self.journal.size())]


def policy_lines(category, spent, budget):
    """Emit budget coverage plus threshold alerts for one category."""
    util = utilization(spent, budget)
    lines = ["CATEGORY name=%s spent=%d budget=%d util=%d status=%s"
             % (category, spent, budget, util, status_for(spent, budget))]
    level = alert_level(util)
    if level is not None:
        lines.append("ALERT category=%s level=%s util=%d" % (category, level, util))
    return lines
