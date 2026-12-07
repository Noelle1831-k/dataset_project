"""Stateful command operations, budget policy and alert triggers."""

from domain import build_budget, build_expense, overrun
from journal import JournalLog
from metrics import format_leaderboard, format_report, stats_line, summary_line
from registry import Repository
from search import build_rows, collect_leaderboard, derive_amounts


class OperationEngine:
    """Apply ledger mutations and projections against shared state."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def register(self, ident, category, amount):
        if self.repository.has_expense(ident):
            return ["ERR EXISTS"]
        self.repository.add_expense(build_expense(ident, category, amount))
        self.journal.record_register(ident)
        lines = ["OK REGISTER id=%s count=%d" % (ident, self.repository.count())]
        return lines + self._alert(category)

    def update(self, ident, category, amount):
        previous = self.repository.get_expense(ident)
        if previous is None:
            return ["ERR NOT_FOUND"]
        self.journal.record_update(previous)
        self.repository.replace_expense(build_expense(ident, category, amount))
        lines = ["OK UPDATE id=%s count=%d" % (ident, self.repository.count())]
        return lines + self._alert(category)

    def remove(self, ident):
        previous = self.repository.get_expense(ident)
        if previous is None:
            return ["ERR NOT_FOUND"]
        self.journal.record_remove(previous)
        self.repository.delete_expense(ident)
        return ["OK REMOVE id=%s count=%d" % (ident, self.repository.count())]

    def budget(self, category, limit):
        old_limit = self.repository.budget_limit(category)
        self.journal.record_budget(category, old_limit)
        self.repository.set_budget(build_budget(category, limit))
        lines = ["OK BUDGET category=%s limit=%d" % (category, limit)]
        return lines + self._alert(category)

    def rollback(self, steps):
        actual = self.journal.rewind(self.repository, steps)
        return ["OK ROLLBACK steps=%d count=%d" % (actual, self.repository.count())]

    def report(self, category=None):
        if category is not None and category not in self.repository.category_names():
            return ["ERR NOT_FOUND"]
        rows = build_rows(self.repository, category)
        amounts = derive_amounts(self.repository, category)
        lines = format_report(rows)
        lines.append(summary_line(rows))
        lines.append(stats_line(amounts))
        return lines

    def leaderboard(self, width, category=None):
        selected = collect_leaderboard(self.repository, width, category)
        lines = format_leaderboard(selected, self.repository.total_spend())
        return lines

    def _alert(self, category):
        limit = self.repository.budget_limit(category)
        excess = overrun(self.repository.spend_for(category), limit)
        if excess > 0:
            return ["ALERT category=%s over=%d" % (category, excess)]
        return []
