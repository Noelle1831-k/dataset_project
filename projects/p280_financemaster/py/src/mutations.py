"""State transitions: INIT, STEP, INVEST and PRICE with atomic validation."""

from parser import parse_nonneg, arity, normalize_name
from store import (
    MAX_MONEY, TICK_BUDGET, DEPT_CODES, level_for, new_state,
)


def trunc_div(num, den):
    if den <= 0:
        return 0
    if num >= 0:
        return num // den
    return -((-num) // den)


def tick_revenue(state):
    demand_bp = 20000 - state["price_bp"]
    scaled = state["base_rev"] * demand_bp // 10000
    factor = 10000 + 500 * state["levels"]["MARKETING"] + 400 * state["levels"]["RND"]
    return scaled * factor // 10000


def tick_opex(state):
    raw = 10000 - 600 * state["levels"]["OPS"] - 300 * state["levels"]["HR"]
    cost_factor = raw if raw > 2000 else 2000
    return state["base_opex"] * cost_factor // 10000


def do_init(tokens, state):
    if not arity(tokens, 3):
        return ["ERR SYNTAX"]
    values = []
    for text in tokens[1:]:
        value = parse_nonneg(text)
        if value is None:
            return ["ERR ARG"]
        if value > MAX_MONEY:
            return ["ERR RANGE"]
        values.append(value)
    fresh = new_state()
    fresh["initialized"] = True
    fresh["cash"] = values[0]
    fresh["base_rev"] = values[1]
    fresh["base_opex"] = values[2]
    state.clear()
    state.update(fresh)
    return ["OK INIT " + str(values[0])]


def do_step(tokens, state):
    if not arity(tokens, 1):
        return ["ERR SYNTAX"]
    count = parse_nonneg(tokens[1])
    if count is None:
        return ["ERR ARG"]
    if count < 1 or count > 60:
        return ["ERR RANGE"]
    if not state["initialized"]:
        return ["ERR NO_INIT"]
    if state["ticks"] + count > TICK_BUDGET:
        return ["ERR CAP"]
    revenue = tick_revenue(state)
    opex = tick_opex(state)
    net = revenue - opex
    delta = net * count
    if state["cash"] + delta < 0:
        return ["ERR INSOLVENT"]
    if state["ticks"] == 0:
        state["best"] = net
        state["worst"] = net
    else:
        if net > state["best"]:
            state["best"] = net
        if net < state["worst"]:
            state["worst"] = net
    index = 0
    while index < count:
        state["nets"].append(net)
        index += 1
    state["ticks"] += count
    state["total_rev"] += revenue * count
    state["total_opex"] += opex * count
    state["cash"] += delta
    total_rev = revenue * count
    total_opex = opex * count
    return ["OK STEP " + str(count) + " " + str(total_rev) + " " + str(total_opex) + " " + str(delta)]


def do_invest(tokens, state):
    if not arity(tokens, 2):
        return ["ERR SYNTAX"]
    dept = normalize_name(tokens[1])
    if dept not in DEPT_CODES:
        return ["ERR ARG"]
    amount = parse_nonneg(tokens[2])
    if amount is None:
        return ["ERR ARG"]
    if amount > MAX_MONEY:
        return ["ERR RANGE"]
    if amount < 10000:
        return ["ERR RANGE"]
    if not state["initialized"]:
        return ["ERR NO_INIT"]
    if amount > state["cash"]:
        return ["ERR NO_FUNDS"]
    state["cash"] -= amount
    state["dept_invest"][dept] += amount
    state["invested"] += amount
    level = level_for(state["dept_invest"][dept])
    state["levels"][dept] = level
    return ["OK INVEST " + dept + " " + str(level) + " " + str(state["dept_invest"][dept]) + " " + str(state["cash"])]


def do_price(tokens, state):
    if not arity(tokens, 1):
        return ["ERR SYNTAX"]
    price = parse_nonneg(tokens[1])
    if price is None:
        return ["ERR ARG"]
    if price < 5000 or price > 15000:
        return ["ERR RANGE"]
    if not state["initialized"]:
        return ["ERR NO_INIT"]
    state["price_bp"] = price
    return ["OK PRICE " + str(price)]
