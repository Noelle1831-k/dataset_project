"""stdin -> stdout dispatcher for the retail manager engine."""

import sys

try:
    from . import analytics
    from . import history
    from . import mutations
    from . import parser
    from . import query
    from . import ranking
    from . import store
except ImportError:
    import analytics
    import history
    import mutations
    import parser
    import query
    import ranking
    import store


def err(code):
    print("ERR %s" % code)


def cmd_init(state, hist, tokens):
    if len(tokens) != 3:
        return err("SYNTAX")
    cash = parser.parse_int(tokens[1])
    capacity = parser.parse_int(tokens[2])
    if not parser.in_range(cash, 0, parser.MAX_CASH):
        return err("ARG")
    if not parser.in_range(capacity, 1, parser.MAX_CAPACITY):
        return err("ARG")
    state.reset(cash, capacity)
    hist.clear()
    print("OK INIT day=0 cash=%d capacity=%d" % (cash, capacity))


def cmd_stock(state, hist, tokens):
    if len(tokens) != 4:
        return err("SYNTAX")
    qty = parser.parse_int(tokens[2])
    cost = parser.parse_int(tokens[3])
    snap = store.snapshot(state)
    code = mutations.stock(state, tokens[1], qty, cost)
    if code is not None:
        return err(code)
    hist.push(snap)
    sku = store.find_sku(state, tokens[1])
    print("OK STOCK %s qty=%d cost=%d cash=%d" % (sku["id"], sku["qty"], sku["cost"], state.cash))


def cmd_price(state, hist, tokens):
    if len(tokens) != 3:
        return err("SYNTAX")
    price = parser.parse_int(tokens[2])
    snap = store.snapshot(state)
    code = mutations.set_price(state, tokens[1], price)
    if code is not None:
        return err(code)
    hist.push(snap)
    print("OK PRICE %s price=%d" % (tokens[1], price))


def cmd_staff(state, hist, tokens):
    if len(tokens) != 3:
        return err("SYNTAX")
    wage = parser.parse_int(tokens[2])
    snap = store.snapshot(state)
    code = mutations.staff(state, tokens[1], wage)
    if code is not None:
        return err(code)
    hist.push(snap)
    if wage == 0:
        print("OK FIRE %s staff=%d" % (tokens[1], len(state.staff)))
    else:
        print("OK STAFF %s wage=%d" % (tokens[1], wage))


def cmd_step(state, hist, tokens):
    if len(tokens) != 2:
        return err("SYNTAX")
    days = parser.parse_int(tokens[1])
    if not parser.in_range(days, 1, parser.MAX_DAYS):
        return err("ARG")
    if not state.ready:
        return err("STATE")
    if state.cash < 0:
        return err("BANKRUPT")
    snap = store.snapshot(state)
    code = analytics.advance(state, days)
    if code is not None:
        return err(code)
    hist.push(snap)
    net = state.revenue - state.cogs - state.wages
    print(
        "OK STEP days=%d day=%d cash=%d revenue=%d profit=%d"
        % (days, state.day, state.cash, state.revenue, net)
    )


def cmd_undo(state, hist):
    if not hist.undo(state):
        return err("NO_UNDO")
    print("OK UNDO day=%d cash=%d" % (state.day, state.cash))


def cmd_report(state, tokens):
    if len(tokens) < 2:
        return err("SYNTAX")
    mode = tokens[1].upper()
    if mode == "STATE":
        if len(tokens) != 2:
            return err("SYNTAX")
        for line in query.state_report(state):
            print(line)
    elif mode == "LIST":
        if len(tokens) != 2:
            return err("SYNTAX")
        for line in query.sku_list(state):
            print(line)
    elif mode == "QUERY":
        if len(tokens) != 3:
            return err("SYNTAX")
        line = query.query_sku(state, tokens[2])
        if line is None:
            return err("NO_SKU")
        print(line)
    elif mode == "RANK":
        if len(tokens) != 3:
            return err("SYNTAX")
        k = parser.parse_int(tokens[2])
        if not parser.in_range(k, 1, parser.MAX_RANK):
            return err("ARG")
        for line in ranking.rank(state, k):
            print(line)
    elif mode == "STATS":
        if len(tokens) != 2:
            return err("SYNTAX")
        print(analytics.stats(state))
    else:
        err("SYNTAX")


def run():
    state = store.GameState()
    hist = history.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        verb = tokens[0].upper()
        if verb == "QUIT":
            return 0
        if verb == "INIT":
            cmd_init(state, hist, tokens)
        elif not state.ready:
            err("STATE")
        elif verb == "STOCK":
            cmd_stock(state, hist, tokens)
        elif verb == "PRICE":
            cmd_price(state, hist, tokens)
        elif verb == "STAFF":
            cmd_staff(state, hist, tokens)
        elif verb == "STEP":
            cmd_step(state, hist, tokens)
        elif verb == "UNDO":
            if len(tokens) != 1:
                err("SYNTAX")
            else:
                cmd_undo(state, hist)
        elif verb == "REPORT":
            cmd_report(state, tokens)
        else:
            err("SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(run())
