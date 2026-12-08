"""Company entity, action vocabulary, limits and integer finance formulas."""

from lexer import clamp, idiv

KIND_INVEST = "INVEST"
KIND_PRICE = "PRICE"
KIND_HIRE = "HIRE"
KIND_CUT = "CUT"
KIND_MARKET = "MARKET"
KINDS = (KIND_INVEST, KIND_PRICE, KIND_HIRE, KIND_CUT, KIND_MARKET)

STATUS_OK = 0
STATUS_VOID = 1
STATUS_LABELS = {STATUS_OK: "OK", STATUS_VOID: "VOID"}

PRICE_MIN = 5000
PRICE_MAX = 15000
MARKET_MIN = 0
MARKET_MAX = 20000
HIRE_MAX = 50
STEP_MAX = 50
MONEY_MAX = 1000000000000
REV_MAX = 10000000
AMOUNT_MAX = 1000000000
TURN_START = 1


def kind_of(text):
    """Map a protocol word to a canonical action kind, or None."""
    candidate = (text or "").strip().upper()
    return candidate if candidate in KINDS else None


class Company:
    """Mutable company state; snapshots are plain deep copies."""

    __slots__ = ("cash", "revenue", "opex", "price_bp", "staff",
                 "market_bp", "turn", "bankrupt")

    def __init__(self, cash, revenue, opex):
        self.cash = cash
        self.revenue = revenue
        self.opex = opex
        self.price_bp = 10000
        self.staff = 0
        self.market_bp = 10000
        self.turn = TURN_START
        self.bankrupt = False

    def copy(self):
        """Return an independent snapshot of this company."""
        clone = Company(self.cash, self.revenue, self.opex)
        clone.price_bp = self.price_bp
        clone.staff = self.staff
        clone.market_bp = self.market_bp
        clone.turn = self.turn
        clone.bankrupt = self.bankrupt
        return clone

    def revenue_rate(self):
        """Effective revenue per turn under the current price and momentum."""
        elastic = 10000 - idiv(self.price_bp - 10000, 4)
        gross = idiv(self.revenue * elastic, 10000)
        return idiv(gross * self.market_bp, 10000)

    def profit_rate(self):
        """Operating profit per turn."""
        return self.revenue_rate() - self.opex

    def score(self):
        """Composite management score in integer points."""
        return (idiv(self.cash, 1000) + idiv(self.profit_rate(), 100)
                + idiv(self.market_bp - 10000, 20))

    def verdict(self):
        """Classify the company for the REPORT command."""
        if self.bankrupt:
            return "BANKRUPT"
        profit = self.profit_rate()
        if profit > 0:
            return "PROFITABLE"
        if profit == 0:
            return "BREAKEVEN"
        return "LOSS"

    def margin_bp(self):
        """Operating margin in basis points."""
        gross = self.revenue_rate()
        return idiv(self.profit_rate() * 10000, gross) if gross > 0 else 0

    def status_label(self):
        """Human-readable solvency status."""
        return "BANKRUPT" if self.bankrupt else "ACTIVE"


# -- action effects ---------------------------------------------------------

def validate_effect(company, kind, amount):
    """Return an error code when the action is illegal, else None."""
    if kind == KIND_PRICE:
        if amount < PRICE_MIN or amount > PRICE_MAX:
            return "RANGE"
        return None
    if amount < 1 or amount > AMOUNT_MAX:
        return "RANGE"
    if kind == KIND_HIRE and amount > HIRE_MAX:
        return "RANGE"
    if kind == KIND_CUT and amount > company.opex:
        return "RANGE"
    if kind == KIND_MARKET and amount > company.cash:
        return "RANGE"
    return None


def apply_effect(company, kind, amount):
    """Apply one validated action to the company in place."""
    if kind == KIND_INVEST:
        company.cash -= amount
        company.revenue += amount * 4 // 100
        company.market_bp = clamp(company.market_bp + amount // 1000,
                                  MARKET_MIN, MARKET_MAX)
    elif kind == KIND_PRICE:
        company.price_bp = amount
        if amount > 10000:
            company.market_bp = clamp(
                company.market_bp - (amount - 10000) // 200, MARKET_MIN, MARKET_MAX)
    elif kind == KIND_HIRE:
        company.staff += amount
        company.opex += amount * 3000
        company.revenue += amount * 1500
    elif kind == KIND_CUT:
        company.opex -= amount
        company.cash -= amount * 15 // 100
        company.market_bp = clamp(company.market_bp - amount // 2000,
                                  MARKET_MIN, MARKET_MAX)
    elif kind == KIND_MARKET:
        company.cash -= amount
        company.market_bp = clamp(company.market_bp + amount // 500,
                                  MARKET_MIN, MARKET_MAX)
    if company.cash < 0:
        company.bankrupt = True
