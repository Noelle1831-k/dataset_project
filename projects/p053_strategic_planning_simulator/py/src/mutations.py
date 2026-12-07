"""State transitions: create, update, delete and invariant checks."""

from store import make_unit


def op_add(store, args):
    if len(args) != 5 and len(args) != 6:
        return "ERR ARG"
    uid, name, kind, power_t, cost_t = args[0], args[1], args[2], args[3], args[4]
    want = "ACTIVE"
    if len(args) == 6:
        want = args[5]
        if want not in ("ACTIVE", "RESERVE"):
            return "ERR ARG"
    if not uid or len(uid) > 16:
        return "ERR ARG"
    for ch in uid:
        if not (ch.isalnum() and ord(ch) < 128):
            return "ERR ARG"
    if not name or len(name) > 16:
        return "ERR ARG"
    if kind not in ("INF", "ARM", "AIR", "SEA"):
        return "ERR ARG"
    power = _num(power_t)
    cost = _num(cost_t)
    if power is None or cost is None:
        return "ERR ARG"
    if power < 0 or power > 1000 or cost < 0 or cost > 1000000:
        return "ERR RANGE"
    if store.has(uid):
        return "ERR DUP"
    if cost > store.budget:
        return "ERR BUDGET"
    store.budget -= cost
    unit = make_unit(uid, name, kind, power, cost)
    unit.status = want
    store.add(unit)
    return "OK ADD " + uid


def op_update(store, args):
    if len(args) != 3:
        return "ERR ARG"
    uid, power_t, cost_t = args
    power = _num(power_t)
    cost = _num(cost_t)
    if power is None or cost is None:
        return "ERR ARG"
    if power < 0 or power > 1000 or cost < 0 or cost > 1000000:
        return "ERR RANGE"
    unit = store.get(uid)
    if unit is None:
        return "ERR NOENT"
    if unit.status == "RETIRED":
        return "ERR STATE"
    delta = cost - unit.cost
    if delta > store.budget:
        return "ERR BUDGET"
    store.budget -= delta
    unit.power = power
    unit.cost = cost
    return "OK UPDATE " + uid


def op_delete(store, args):
    if len(args) != 1:
        return "ERR ARG"
    uid = args[0]
    unit = store.get(uid)
    if unit is None:
        return "ERR NOENT"
    store.remove(uid)
    store.budget += unit.cost
    return "OK DEL " + uid


def op_step(store, args):
    if len(args) != 1:
        return "ERR ARG"
    step = _num(args[0])
    if step is None:
        return "ERR ARG"
    if step < 1 or step > 1000:
        return "ERR RANGE"
    retired = 0
    for i in range(step):
        store.tick += 1
        retired += _advance(store)
    return "OK STEP " + str(step) + " " + str(retired)


def _advance(store):
    retired = 0
    for uid in store.ids():
        unit = store.units[uid]
        if unit.status == "ACTIVE":
            if unit.power < 1000:
                unit.power += 1
        elif unit.status == "RESERVE":
            if store.tick % 2 == 0:
                if unit.power < 1000:
                    unit.power += 1
            else:
                if store.budget >= 1:
                    store.budget -= 1
                else:
                    store.budget = 0
                    unit.status = "RETIRED"
                    unit.power = 0
                    retired += 1
    return retired


def _num(text):
    if not text:
        return None
    tag = 1
    pos = 0
    if text[0] == "-":
        tag = -1
        pos = 1
        if len(text) == 1:
            return None
    for i in range(pos, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    return tag * int(text[pos:])
