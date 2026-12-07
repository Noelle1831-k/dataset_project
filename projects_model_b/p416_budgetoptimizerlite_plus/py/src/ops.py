"""Stateful budget operations and command-level policy checks."""

from domain import KIND_EXPENSE, KIND_INCOME, KINDS, build_plan, build_transaction
from lexer import (
    MAX_MONEY,
    LexError,
    decode_category,
    decode_enum,
    decode_id,
    decode_int,
    require_fields,
)
from metrics import report_lines
from search import rank_lines


class OperationEngine:
    """Coordinates validated mutations, reports, and ranking."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _lookup(self, plan_id):
        plan = self.repository.get(plan_id)
        if plan is None:
            raise LexError("E_NOT_FOUND", "plan")
        return plan

    def register(self, fields):
        require_fields(fields, ("id", "income", "goal"))
        plan_id = decode_id(fields)
        income = decode_int(fields, "income", 0, MAX_MONEY)
        goal = decode_int(fields, "goal", 0, MAX_MONEY)
        if self.repository.get(plan_id) is not None:
            raise LexError("E_DUP", "plan")
        self.journal.capture(self.repository.snapshot(), "REGISTER")
        self.repository.add(build_plan(plan_id, income, goal))
        return ["OK REGISTER id=%s income=%d goal=%d" % (plan_id, income, goal)]

    def record(self, fields):
        require_fields(fields, ("id", "kind", "category", "amount"))
        plan_id = decode_id(fields)
        kind = decode_enum(fields, "kind", KINDS)
        category = decode_category(fields)
        amount = decode_int(fields, "amount", 1, MAX_MONEY)
        plan = self._lookup(plan_id)
        self.journal.capture(self.repository.snapshot(), "RECORD")
        entry = build_transaction(kind, category, amount)
        plan.records.append(entry)
        seq = self.repository.take_sequence()
        return [
            "OK RECORD id=%s seq=%d kind=%s category=%s amount=%d"
            % (plan_id, seq, kind, category, amount)
        ]

    def update(self, fields):
        require_fields(fields, ("id",), ("income", "goal"))
        if "income" not in fields and "goal" not in fields:
            raise LexError("E_ARG", "update field")
        plan_id = decode_id(fields)
        plan = self._lookup(plan_id)
        income = decode_int(fields, "income", 0, MAX_MONEY, plan.income)
        goal = decode_int(fields, "goal", 0, MAX_MONEY, plan.goal)
        self.journal.capture(self.repository.snapshot(), "UPDATE")
        plan.income = income
        plan.goal = goal
        return ["OK UPDATE id=%s income=%d goal=%d" % (plan_id, income, goal)]

    def remove(self, fields):
        require_fields(fields, ("id",))
        plan_id = decode_id(fields)
        self._lookup(plan_id)
        self.journal.capture(self.repository.snapshot(), "REMOVE")
        self.repository.remove(plan_id)
        return ["OK REMOVE id=%s" % plan_id]

    def report(self, fields):
        require_fields(fields, ("id",))
        plan_id = decode_id(fields)
        return report_lines(self._lookup(plan_id))

    def rank(self, fields):
        return rank_lines(self.repository, fields)

    def rollback(self, fields):
        require_fields(fields, (), ("steps",))
        steps = decode_int(fields, "steps", 1, 20, 1)
        restored, revision = self.journal.rollback(self.repository, steps)
        return [
            "OK ROLLBACK requested=%d restored=%d revision=%d"
            % (steps, restored, revision)
        ]
