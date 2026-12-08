"""Domain entities, product catalog and advisory policy constants."""

from dataclasses import dataclass, field
from typing import Dict

from lexer import LexError, check_ident, parse_int

RISK_TIERS = {"low": 0, "mid": 1, "high": 2}
PRODUCTS = {
    "bond": (0, 300),
    "cash": (0, 100),
    "equity": (2, 700),
    "fund": (1, 450),
}
PRODUCT_ORDER = ("bond", "cash", "equity", "fund")
MAX_BUDGET = 1_000_000_000_000
MAX_AMOUNT = 1_000_000_000_000
MAX_ID = 16
MAX_NAME = 20


@dataclass
class Client:
    """One advisory client with four product allocation slots."""

    cid: str
    name: str
    budget: int
    risk: str
    allocations: Dict[str, int] = field(default_factory=dict)


def build_client(fields):
    """Validate fields and construct a fresh client entity."""
    cid = check_ident(fields["client"], MAX_ID)
    name = check_ident(fields["name"], MAX_NAME, dash=True)
    budget = parse_int(fields["budget"], 0, MAX_BUDGET)
    risk = fields["risk"]
    if risk not in RISK_TIERS:
        raise LexError("ARG")
    return Client(cid, name, budget, risk, {code: 0 for code in PRODUCTS})


def invested(client):
    """Total allocated cents across all products."""
    return sum(client.allocations.values())


def free_budget(client):
    """Unallocated budget, never negative by construction."""
    return client.budget - invested(client)


def gain_of(client):
    """Projected integer gain in cents."""
    total = 0
    for code in PRODUCT_ORDER:
        bps = PRODUCTS[code][1]
        total += client.allocations[code] * bps // 10000
    return total


def score_of(client):
    """Budget plus projected gain, the ranking score."""
    return client.budget + gain_of(client)


def compatible(client_risk, product):
    """Check the risk band required by a product."""
    required = PRODUCTS[product][0]
    return required <= RISK_TIERS[client_risk]
