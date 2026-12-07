"""Stateful mutation policies; each success records one undo checkpoint."""
from domain import CLOSED, OPEN, build_sale, valid_goal
from lexer import MAX_AMOUNT


def apply_register(registry, journal, ident, rep, region, amount):
    """Create a new OPEN sale, rejecting duplicate identifiers."""
    if registry.exists(ident):
        return "ERR EXISTS"
    sale = build_sale(ident, rep, region, amount)
    if sale is None:
        return "ERR ARG"
    journal.checkpoint(registry)
    registry.add(sale)
    return "OK REGISTER id={0} status=OPEN amount={1}".format(ident, amount)


def apply_update(registry, journal, ident, amount):
    """Change a sale amount while retaining its lifecycle state."""
    sale = registry.get(ident)
    if sale is None:
        return "ERR NOT_FOUND"
    if amount < 0 or amount > MAX_AMOUNT:
        return "ERR RANGE"
    journal.checkpoint(registry)
    registry.replace(sale.with_amount(amount))
    return "OK UPDATE id={0} amount={1}".format(ident, amount)


def apply_close(registry, journal, ident):
    """Close an OPEN sale exactly once."""
    sale = registry.get(ident)
    if sale is None:
        return "ERR NOT_FOUND"
    if sale.status != OPEN:
        return "ERR STATE"
    journal.checkpoint(registry)
    registry.replace(sale.transition(CLOSED))
    return "OK CLOSE id={0} amount={1}".format(ident, sale.amount)


def apply_remove(registry, journal, ident):
    """Delete an existing sale after taking an undo checkpoint."""
    if not registry.exists(ident):
        return "ERR NOT_FOUND"
    journal.checkpoint(registry)
    registry.remove(ident)
    return "OK REMOVE id={0}".format(ident)


def apply_goal(registry, journal, rep, target):
    """Set or replace a representative's positive sales target."""
    if not valid_goal(target):
        return "ERR ARG"
    journal.checkpoint(registry)
    registry.set_goal(rep, target)
    return "OK GOAL rep={0} target={1}".format(rep, target)
