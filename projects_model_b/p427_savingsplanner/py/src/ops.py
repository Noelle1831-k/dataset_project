"""Stateful savings operations, policy rules and threshold alert triggers."""
from lexer import (ProtocolError, need_int, need_str, opt_int, opt_str,
                   reject_extra)
from domain import (ALERT_THRESHOLDS, build_goal, validate_amount,
                    validate_category, validate_due, validate_id,
                    validate_status, validate_target)
from journal import JournalLog
from registry import KIND_EXPENSE, KIND_INCOME, Registry
import metrics
import search

MUTATION_VERBS = ("INCOME", "EXPENSE", "GOAL", "FUND")
REPORT_SCOPES = ("all", "goals")


class OperationEngine:
    """Applies one protocol verb at a time against one persistent registry."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.thresholds = ALERT_THRESHOLDS

    def handle(self, verb, fields):
        if verb == "INCOME":
            return self.apply_income(fields)
        if verb == "EXPENSE":
            return self.apply_expense(fields)
        if verb == "GOAL":
            return self.apply_goal(fields)
        if verb == "FUND":
            return self.apply_fund(fields)
        if verb == "REPORT":
            return self.apply_report(fields)
        if verb == "LEADERBOARD":
            return self.apply_leaderboard(fields)
        if verb == "ROLLBACK":
            return self.apply_rollback(fields)
        raise ProtocolError("UNKNOWN")

    def apply_income(self, fields):
        reject_extra(fields, ("id", "amount", "category"))
        txn_id = validate_id(need_str(fields, "id"), "txn")
        amount = validate_amount(need_int(fields, "amount"))
        category = validate_category(need_str(fields, "category"))
        if self.registry.has_txn(txn_id):
            raise ProtocolError("DUP_ID")
        self.registry.check_txn_slot()
        self.registry.check_category_slot(category)
        self.journal.capture(self.registry)
        self.registry.add_txn(txn_id, amount, category, KIND_INCOME)
        return [metrics.format_income(txn_id, amount,
                                      self.registry.income_cents,
                                      self.registry.net_cents())]

    def apply_expense(self, fields):
        reject_extra(fields, ("id", "amount", "category"))
        txn_id = validate_id(need_str(fields, "id"), "txn")
        amount = validate_amount(need_int(fields, "amount"))
        category = validate_category(need_str(fields, "category"))
        if self.registry.has_txn(txn_id):
            raise ProtocolError("DUP_ID")
        self.registry.check_txn_slot()
        self.registry.check_category_slot(category)
        self.journal.capture(self.registry)
        self.registry.add_txn(txn_id, amount, category, KIND_EXPENSE)
        return [metrics.format_expense(txn_id, amount,
                                       self.registry.expense_cents,
                                       self.registry.net_cents())]

    def apply_goal(self, fields):
        reject_extra(fields, ("id", "target", "due"))
        goal_id = validate_id(need_str(fields, "id"), "goal")
        target = validate_target(need_int(fields, "target"))
        due = validate_due(need_int(fields, "due"))
        if goal_id in self.registry.goals:
            raise ProtocolError("DUP_ID")
        self.registry.check_goal_slot()
        self.journal.capture(self.registry)
        goal = self.registry.add_goal(goal_id, target, due, build_goal)
        return [metrics.format_goal(goal)]

    def apply_fund(self, fields):
        reject_extra(fields, ("id", "amount"))
        goal = self.registry.find_goal(need_str(fields, "id"))
        amount = validate_amount(need_int(fields, "amount"))
        before = goal.progress_bp()
        self.journal.capture(self.registry)
        goal.funded_cents += amount
        after = goal.progress_bp()
        lines = [metrics.format_fund(goal, amount)]
        for threshold in self.thresholds:
            if before < threshold <= after:
                lines.append(metrics.format_alert(goal.goal_id, threshold))
        return lines

    def apply_report(self, fields):
        reject_extra(fields, ("id", "scope"))
        goal_id = opt_str(fields, "id")
        scope = opt_str(fields, "scope")
        if goal_id is not None and scope is not None:
            raise ProtocolError("SYNTAX")
        if goal_id is not None:
            goal = self.registry.find_goal(validate_id(goal_id, "goal"))
            return [metrics.format_report(goal)]
        if scope is None:
            raise ProtocolError("SYNTAX")
        if scope not in REPORT_SCOPES:
            raise ProtocolError("RANGE")
        return [metrics.format_summary(self.registry)]

    def apply_leaderboard(self, fields):
        reject_extra(fields, ("sort", "top", "status", "min_bp"))
        sort_key = need_str(fields, "sort")
        if sort_key not in search.SORT_KEYS:
            raise ProtocolError("RANGE")
        top = need_int(fields, "top")
        if top < 1:
            raise ProtocolError("RANGE")
        status = opt_str(fields, "status")
        if status is not None:
            validate_status(status)
        min_bp = opt_int(fields, "min_bp")
        if min_bp is not None and (min_bp < 0 or min_bp > 10000):
            raise ProtocolError("RANGE")
        rows, count = search.build_leaderboard(
            self.registry.goal_list(), sort_key, top, status, min_bp)
        return search.format_leaderboard(sort_key, top, count, rows)

    def apply_rollback(self, fields):
        reject_extra(fields, ("n",))
        steps = need_int(fields, "n")
        if steps < 1:
            raise ProtocolError("RANGE")
        restored = self.journal.rollback(self.registry, steps)
        return [metrics.format_rollback(steps, restored,
                                        self.registry.goal_count(),
                                        self.registry.net_cents())]
