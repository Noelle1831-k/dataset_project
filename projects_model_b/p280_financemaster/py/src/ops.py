"""Stateful operation engine: policy rules, guards and alert thresholds."""

from domain import (MONEY_MAX, REV_MAX, STEP_MAX, Company, apply_effect,
                    kind_of, validate_effect)
from journal import JournalLog
from registry import Registry

UNDO_MAX = 1024


class OperationEngine:
    """Owns the company, its ledger and its rollback journal."""

    def __init__(self):
        self.company = None
        self.registry = Registry()
        self.journal = JournalLog()

    def ready(self):
        """True once INIT has produced a company."""
        return self.company is not None

    def init(self, cash, revenue, opex):
        """Create the company exactly once."""
        if self.company is not None:
            return "ALREADY_INIT", None
        for value, limit in ((cash, MONEY_MAX), (revenue, REV_MAX), (opex, MONEY_MAX)):
            if value < 0 or value > limit:
                return "RANGE", None
        self.company = Company(cash, revenue, opex)
        return "", {"cash": cash, "revenue": revenue, "opex": opex,
                    "turn": self.company.turn}

    def act(self, kind_text, amount):
        """Commit one action after validating policy and funds."""
        if not self.ready():
            return "NOT_INIT", None
        company = self.company
        if company.bankrupt:
            return "BANKRUPT", None
        kind = kind_of(kind_text)
        if kind is None:
            return "UNKNOWN_KIND", None
        code = validate_effect(company, kind, amount)
        if code:
            return code, None
        self.journal.record(company)
        committed_turn = company.turn
        apply_effect(company, kind, amount)
        company.turn += 1
        action = self.registry.add(kind, amount, committed_turn)
        return "", {"id": action.id, "turn": company.turn,
                    "cash": company.cash, "score": company.score()}

    def step(self, count):
        """Advance turns, accruing profit and detecting insolvency."""
        if not self.ready():
            return "NOT_INIT", None
        company = self.company
        if company.bankrupt:
            return "BANKRUPT", None
        if count < 1 or count > STEP_MAX:
            return "RANGE", None
        for _ in range(count):
            company.cash += company.profit_rate()
            company.turn += 1
            if company.cash < 0:
                company.bankrupt = True
                break
        return "", {"turn": company.turn, "cash": company.cash,
                    "revenue": company.revenue_rate(), "opex": company.opex,
                    "profit": company.profit_rate()}

    def undo(self, count):
        """Void the newest actions and restore the matching snapshot."""
        if not self.ready():
            return "NOT_INIT", None
        if count < 1 or count > UNDO_MAX:
            return "RANGE", None
        if self.journal.depth() == 0:
            return "EMPTY", None
        if not self.journal.can_undo(count) or self.registry.active_count() < count:
            return "NOT_FOUND", None
        voided = self.registry.void_last(count)
        restored = self.journal.rollback(count)
        if voided < 0 or restored is None:
            return "NOT_FOUND", None
        self.company = restored
        return "", {"reverted": voided, "turn": restored.turn,
                    "cash": restored.cash, "actions": self.registry.active_count()}

    def report(self):
        """Evaluation packet for REPORT, including price and solvency alerts."""
        if not self.ready():
            return "NOT_INIT", None
        company = self.company
        alerts = []
        if company.price_bp > 12000:
            alerts.append("PRICE_HIGH")
        if company.market_bp < 8000:
            alerts.append("MARKET_WEAK")
        if company.opex > company.revenue:
            alerts.append("COST_HEAVY")
        payload = {"score": company.score(), "profit": company.profit_rate(),
                   "margin_bp": company.margin_bp(), "verdict": company.verdict(),
                   "state": {"cash": company.cash, "revenue": company.revenue,
                             "opex": company.opex, "price_bp": company.price_bp,
                             "staff": company.staff, "market_bp": company.market_bp,
                             "turn": company.turn,
                             "actions": self.registry.active_count(),
                             "status": company.status_label()},
                   "alerts": alerts}
        return "", payload
