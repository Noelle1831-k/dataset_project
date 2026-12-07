"""Create/update/delete transitions plus the day-tick simulation engine."""

from parser import INT32_MAX
from store import Booking, MAX_DRAW, MIN_FEE, SLOT_COUNT

MAX_FEE = 100000
MAX_PRICE = 100000
MAX_BUDGET = 1000000000
WEATHER_NAMES = ["sunny", "clear", "rain", "storm", "heat"]
WEATHER_BP = [12000, 10800, 8500, 7000, 9500]
CAPACITY = 20000


def require_init(state):
    return state.initialized


def book(state, hist, ident, genre, fee, draw, slot):
    if not require_init(state):
        return "ERR E_STATE"
    valid_fee = fee is not None and MIN_FEE <= fee <= MAX_FEE
    valid_draw = draw is not None and 1 <= draw <= MAX_DRAW
    valid_slot = slot is not None and 1 <= slot <= SLOT_COUNT
    if not valid_fee or not valid_draw:
        return "ERR E_ARGS"
    if not valid_slot:
        return "ERR E_SLOT"
    existing = state.find(ident)
    if existing is None:
        if state.slot_owner(slot) is not None:
            return "ERR E_SLOT"
        if state.count() >= SLOT_COUNT:
            return "ERR E_LIMIT"
        if state.budget < fee:
            return "ERR E_BUDGET"
        hist.record(state.snapshot())
        state.bookings.append(Booking(ident, genre, fee, draw, slot))
        state.budget -= fee
        state.spent += fee
        return "OK book " + ident + " slot=" + str(slot) + " fee=" + str(fee)
    other = state.slot_owner(slot)
    if other is not None and other.id != ident:
        return "ERR E_SLOT"
    net = fee - existing.fee
    if state.budget - net < 0:
        return "ERR E_BUDGET"
    hist.record(state.snapshot())
    state.budget -= net
    state.spent += net
    existing.genre = genre
    existing.fee = fee
    existing.draw = draw
    existing.slot = slot
    return "OK update " + ident + " slot=" + str(slot) + " fee=" + str(fee)


def cancel(state, hist, ident):
    if not require_init(state):
        return "ERR E_STATE"
    target = state.find(ident)
    if target is None:
        return "ERR E_NOID"
    refund = (target.fee * 90) // 100
    hist.record(state.snapshot())
    state.bookings.remove(target)
    state.budget += refund
    state.spent -= refund
    return "OK cancel " + ident + " refund=" + str(refund)


def set_price(state, hist, cents):
    if not require_init(state):
        return "ERR E_STATE"
    if cents is None or cents < 0 or cents > MAX_PRICE:
        return "ERR E_PRICE"
    hist.record(state.snapshot())
    state.price_cents = cents
    return "OK price " + str(cents)


def demand_bp(price):
    if price <= 6000:
        value = 10000 + ((6000 - price) // 6)
        return min(13000, value)
    value = 10000 - ((price - 6000) // 3)
    return max(2500, value)


def simulate_day(state):
    """Advance exactly one day, returning the metrics of that day."""
    day = state.day + 1
    weather = day % 5
    weather_bp = WEATHER_BP[weather]
    comp_bp = 6000 if day % 7 == 3 else 10000
    rep_bp = 7000 + state.reputation * 60
    raw = (state.draw_sum() * weather_bp) // 10000
    attendance = (raw * demand_bp(state.price_cents)) // 10000
    attendance = (attendance * rep_bp) // 10000
    attendance = (attendance * comp_bp) // 10000
    if attendance > CAPACITY:
        attendance = CAPACITY
    revenue = attendance * state.price_cents
    delta = 0
    crowd = (attendance * 10000) // CAPACITY
    if crowd >= 8500:
        delta += 3
    elif crowd >= 5000:
        delta += 1
    elif crowd < 1500:
        delta -= 2
    if state.price_cents > 12000:
        delta -= 2
    elif state.price_cents < 2000:
        delta += 1
    if weather == 3:
        delta -= 1
    if state.count() == 0:
        delta -= 2
    state.day = day
    state.tickets += attendance
    state.revenue_cents += revenue
    state.budget += revenue // 100
    state.reputation = max(0, min(100, state.reputation + delta))
    return {"weather": weather, "tickets": attendance, "revenue": revenue, "delta": delta}


def step(state, hist, days, formatter):
    if not require_init(state):
        return ["ERR E_STATE"]
    if days is None or days < 1 or days > 30:
        return ["ERR E_DAYS"]
    hist.record(state.snapshot())
    lines = []
    total_tickets = 0
    total_revenue = 0
    for _ in range(days):
        metrics = simulate_day(state)
        total_tickets += metrics["tickets"]
        total_revenue += metrics["revenue"]
        lines.append(formatter(state.day, metrics))
    lines.append("STEP days=" + str(days) + " tickets=" + str(total_tickets)
                 + " revenue_cents=" + str(total_revenue)
                 + " rep=" + str(state.reputation) + " day=" + str(state.day))
    return lines
