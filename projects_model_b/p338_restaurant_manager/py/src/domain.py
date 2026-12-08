"""Restaurant entities, invariants and mutable game state."""
from dataclasses import dataclass, field
from lexer import LexError

REP_MIN, REP_MAX = 0, 1000


@dataclass
class Staff:
    """A kitchen or service employee."""
    id: str
    skill: int
    wage: int


@dataclass
class MenuItem:
    """A sellable dish with per-unit economics and lifetime sales."""
    id: str
    price: int
    cost: int
    quality: int
    sold: int = 0
    revenue: int = 0
    food_cost: int = 0


@dataclass
class Game:
    """All mutable simulation state; journal lives separately."""
    initialized: bool = False
    budget: int = 0
    seats: int = 0
    reputation: int = 500
    tick: int = 0
    revenue: int = 0
    cost: int = 0
    served: int = 0
    turned: int = 0
    staff: list = field(default_factory=list)
    menu: list = field(default_factory=list)


def valid_id(value):
    return 1 <= len(value) <= 8 and all(ch.isalnum() or ch in "_-" for ch in value)


def make_staff(ident, skill, wage):
    if not valid_id(ident):
        raise LexError("BAD_ARG")
    return Staff(ident, skill, wage)


def make_menu(ident, price, cost, quality):
    if not valid_id(ident):
        raise LexError("BAD_ARG")
    if cost > price:
        raise LexError("POLICY")
    return MenuItem(ident, price, cost, quality)


def reset_game(budget, seats):
    return Game(True, budget, seats, 500, 0, 0, 0, 0, 0, [], [])


def clamp_reputation(value):
    return max(REP_MIN, min(REP_MAX, value))
