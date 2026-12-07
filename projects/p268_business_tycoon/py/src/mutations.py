"""All state transitions: staffing, procurement, pricing, ads and payroll ticks."""

from parser import Err, arg_int, in_range, name_arg, need, sku_arg
from store import MAX_EMPLOYEES, MAX_SKUS

SALARY_CAP = 10000000
PRICE_CAP = 100000000
QTY_CAP = 100000
STEP_CAP = 1000


def hire(state, toks):
    """Register a new employee with a unique id."""
    need(toks, 5)
    emp_id = in_range(arg_int(toks, 1), 1, 999999)
    name = name_arg(toks[2])
    skill = in_range(arg_int(toks, 3), 0, 100)
    salary = in_range(arg_int(toks, 4), 0, SALARY_CAP)
    if emp_id in state.employees:
        raise Err("DUPLICATE")
    if len(state.employees) >= MAX_EMPLOYEES:
        raise Err("LIMIT")
    state.employees[emp_id] = {
        "id": emp_id,
        "name": name,
        "skill": skill,
        "salary": salary,
    }
    return ["OK HIRE %d" % emp_id]


def fire(state, toks):
    """Remove an employee, freeing their salary from future payroll."""
    need(toks, 2)
    emp_id = arg_int(toks, 1)
    if emp_id not in state.employees:
        raise Err("NOT_FOUND")
    del state.employees[emp_id]
    return ["OK FIRE %d" % emp_id]


def payraise(state, toks):
    """Apply an integer percentage raise with a hard salary ceiling."""
    need(toks, 3)
    emp_id = arg_int(toks, 1)
    pct = in_range(arg_int(toks, 2), 0, 100)
    if emp_id not in state.employees:
        raise Err("NOT_FOUND")
    rec = state.employees[emp_id]
    updated = rec["salary"] * (100 + pct) // 100
    if updated > SALARY_CAP:
        raise Err("DOMAIN")
    rec["salary"] = updated
    return ["OK RAISE %d %d" % (emp_id, updated)]


def buy(state, toks):
    """Purchase stock, folding the spend into the SKU cost basis."""
    need(toks, 4)
    sku = sku_arg(toks[1])
    qty = in_range(arg_int(toks, 2), 1, QTY_CAP)
    unit = in_range(arg_int(toks, 3), 0, PRICE_CAP)
    total = qty * unit
    if total > state.cash:
        raise Err("FUNDS")
    if state.stock_total() + qty > state.capacity:
        raise Err("CAPACITY")
    if sku not in state.skus:
        if len(state.skus) >= MAX_SKUS:
            raise Err("LIMIT")
        state.skus[sku] = {"qty": 0, "price": 0, "basis": 0}
    rec = state.skus[sku]
    rec["qty"] += qty
    rec["basis"] += total
    state.cash -= total
    return ["OK BUY %s %d %d" % (sku, qty, total)]


def price(state, toks):
    """Set the unit selling price for an existing SKU."""
    need(toks, 3)
    sku = sku_arg(toks[1])
    amount = in_range(arg_int(toks, 2), 0, PRICE_CAP)
    if sku not in state.skus:
        raise Err("NOT_FOUND")
    state.skus[sku]["price"] = amount
    return ["OK PRICE %s %d" % (sku, amount)]


def sell(state, toks):
    """Sell stock, removing cost basis proportionally to the units shipped."""
    need(toks, 3)
    sku = sku_arg(toks[1])
    qty = in_range(arg_int(toks, 2), 1, QTY_CAP)
    if sku not in state.skus:
        raise Err("NOT_FOUND")
    rec = state.skus[sku]
    before = rec["qty"]
    if before < qty:
        raise Err("STOCK")
    revenue = qty * rec["price"]
    removed = rec["basis"] * qty // before
    rec["basis"] -= removed
    rec["qty"] = before - qty
    if rec["qty"] == 0:
        rec["basis"] = 0
    state.cash += revenue
    state.revenue += revenue
    state.profit += revenue - removed
    return ["OK SELL %s %d %d" % (sku, qty, revenue)]


def market(state, toks):
    """Spend cash on advertising, which sets the deterministic demand tier."""
    need(toks, 2)
    budget = in_range(arg_int(toks, 1), 0, PRICE_CAP)
    if budget > state.cash:
        raise Err("FUNDS")
    state.cash -= budget
    state.marketing += budget
    return ["OK MARKET %d %d" % (budget, state.level())]


def step(state, toks):
    """Advance ticks: payroll, ad decay, then demand-driven auto sales."""
    need(toks, 2)
    ticks = in_range(arg_int(toks, 1), 1, STEP_CAP)
    salaries = state.payroll()
    if salaries * ticks > state.cash:
        raise Err("FUNDS")
    revenue = 0
    i = 0
    while i < ticks:
        state.cash -= salaries
        state.tick += 1
        state.marketing = state.marketing * 9 // 10
        level = state.level()
        for key in state.sku_keys():
            rec = state.skus[key]
            if rec["qty"] <= 0 or rec["price"] <= 0:
                continue
            demand = 1 + level
            if demand > rec["qty"]:
                demand = rec["qty"]
            money = demand * rec["price"]
            removed = rec["basis"] * demand // rec["qty"]
            rec["basis"] -= removed
            rec["qty"] -= demand
            if rec["qty"] == 0:
                rec["basis"] = 0
            state.cash += money
            state.revenue += money
            state.profit += money - removed
            revenue += money
        i += 1
    return ["OK STEP %d %d %d %d" % (ticks, state.tick, state.cash, revenue)]
