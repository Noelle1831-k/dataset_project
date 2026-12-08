"""Stateful retail operations and mutation policy."""
from domain import (
    MAX_SKUS, MAX_STOCK, add_stock, get_sku, make_store, net_profit, sell_day,
)
from lexer import Parsed, parse_int, validate_id, validate_sku


def _fail(code):
    return (False, code, "")


def _ok(line):
    return (True, None, line)


def apply_mutation(reg, parsed, journal=None, record=True):
    """Validate and apply one state-changing command."""
    cmd = parsed.cmd
    if cmd == "OPEN":
        if len(parsed.args) != 3:
            return _fail("ARG")
        sid, region, cash_token = parsed.args
        if not validate_id(sid):
            return _fail("ID")
        if not validate_id(region):
            return _fail("REGION")
        cash = parse_int(cash_token, 10000, 1000000000)
        if cash is None:
            return _fail("ARG")
        store = make_store(sid, region, cash)
        code = reg.add(store)
        if code is not None:
            return _fail(code)
        if record and journal is not None:
            journal.append(parsed)
        return _ok("OK OPENED %s CASH=%d" % (sid, cash))

    if cmd == "BUY":
        if len(parsed.args) != 4:
            return _fail("ARG")
        sid, sku, qty_token, cost_token = parsed.args
        store = reg.find(sid)
        if store is None:
            return _fail("NOT_FOUND")
        if not validate_sku(sku):
            return _fail("SKU")
        qty = parse_int(qty_token, 1, 500)
        cost = parse_int(cost_token, 1, 1000000)
        if qty is None or cost is None:
            return _fail("ARG")
        item = get_sku(store, sku)
        held = 0 if item is None else item.qty
        if held + qty > MAX_STOCK:
            return _fail("RANGE")
        if item is None and len(store.items) >= MAX_SKUS:
            return _fail("CAPACITY")
        if store.cash < qty * cost:
            return _fail("FUNDS")
        add_stock(store, sku, qty, cost)
        if record and journal is not None:
            journal.append(parsed)
        return _ok("OK BOUGHT %s %s QTY=%d CASH=%d" % (sid, sku, held + qty, store.cash))

    if cmd == "PRICE":
        if len(parsed.args) != 3:
            return _fail("ARG")
        sid, sku, price_token = parsed.args
        store = reg.find(sid)
        if store is None:
            return _fail("NOT_FOUND")
        item = get_sku(store, sku)
        if item is None:
            return _fail("SKU")
        price = parse_int(price_token, 1, 10000000)
        if price is None:
            return _fail("PRICE")
        item.price = price
        if record and journal is not None:
            journal.append(parsed)
        return _ok("OK PRICED %s %s PRICE=%d" % (sid, sku, price))

    if cmd == "CAMPAIGN":
        if len(parsed.args) != 4:
            return _fail("ARG")
        sid, budget_token, lift_token, days_token = parsed.args
        store = reg.find(sid)
        if store is None:
            return _fail("NOT_FOUND")
        budget = parse_int(budget_token, 100, 100000000)
        lift = parse_int(lift_token, 0, 4000)
        days = parse_int(days_token, 1, 30)
        if budget is None or lift is None or days is None:
            return _fail("ARG")
        if store.cash < budget:
            return _fail("FUNDS")
        store.cash -= budget
        store.lift_bps = max(store.lift_bps, lift)
        store.lift_days = max(store.lift_days, days)
        if record and journal is not None:
            journal.append(parsed)
        return _ok("OK CAMPAIGN %s LIFT=%d DAYS=%d CASH=%d" % (sid, lift, days, store.cash))

    if cmd == "STEP":
        if len(parsed.args) != 1:
            return _fail("ARG")
        days = parse_int(parsed.args[0], 1, 30)
        if days is None:
            return _fail("ARG")
        revenue = 0
        units = 0
        for _ in range(days):
            for store in reg.ordered():
                sold_revenue, sold_units = sell_day(store)
                revenue += sold_revenue
                units += sold_units
                store.days += 1
                if store.lift_days > 0:
                    store.lift_days -= 1
                    if store.lift_days == 0:
                        store.lift_bps = 0
        cash = sum(store.cash for store in reg.stores.values())
        if record and journal is not None:
            journal.append(parsed)
        return _ok("OK STEPPED DAYS=%d REVENUE=%d UNITS=%d CASH=%d" % (days, revenue, units, cash))
    return _fail("STATE")


def rebuild(reg, entries):
    """Reset state and replay retained journal records without recording."""
    reg.reset()
    for cmd, args in entries:
        parsed = Parsed(cmd, list(args))
        ok, _, _ = apply_mutation(reg, parsed, None, False)
        if not ok:
            return False
    return True
