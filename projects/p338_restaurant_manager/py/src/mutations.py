"""Purchases, menu upserts, staffing and service transitions."""

from parser import parse_int, parse_name
import store


def add_dish(state, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    name = parse_name(args[0])
    price = parse_int(args[1])
    units = parse_int(args[2])
    prep = parse_int(args[3])
    if name is None or price is None or units is None or prep is None:
        return "ERR SYNTAX"
    if price < 1 or price > 100000 or units < 1 or units > 100 or prep < 1 or prep > 600:
        return "ERR ARG"
    dish = store.find_dish(state, name)
    if dish is None:
        if len(state["dishes"]) >= store.MAX_DISHES:
            return "ERR LIMIT"
        dish = {
            "name": name,
            "price": price,
            "units": units,
            "prep_ms": prep,
            "plates": 0,
            "revenue": 0,
            "cost": 0,
        }
        state["dishes"].append(dish)
    else:
        dish["price"] = price
        dish["units"] = units
        dish["prep_ms"] = prep
    return "OK DISH " + name


def add_staff(state, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    staff_id = parse_int(args[0])
    skill = parse_int(args[1])
    wage = parse_int(args[2])
    if staff_id is None or skill is None or wage is None:
        return "ERR SYNTAX"
    if staff_id < 1 or staff_id > 9999 or skill < 0 or skill > 100 or wage < 0 or wage > 100000:
        return "ERR ARG"
    member = store.find_staff(state, staff_id)
    if member is None:
        if len(state["staff"]) >= store.MAX_STAFF:
            return "ERR LIMIT"
        member = {"id": staff_id, "skill": skill, "wage": wage}
        state["staff"].append(member)
    else:
        member["skill"] = skill
        member["wage"] = wage
    return "OK STAFF %d" % staff_id


def buy(state, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    qty = parse_int(args[0])
    if qty is None:
        return "ERR SYNTAX"
    if qty < 1 or qty > 1000:
        return "ERR ARG"
    total = qty * store.UNIT_COST
    if state["cash"] < total:
        return "ERR CASH"
    state["cash"] -= total
    state["stock"] += qty
    return "OK BUY %d %d" % (qty, state["stock"])


def serve(state, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    name = parse_name(args[0])
    plates = parse_int(args[1])
    if name is None or plates is None:
        return "ERR SYNTAX"
    if plates < 1 or plates > 50:
        return "ERR ARG"
    dish = store.find_dish(state, name)
    if dish is None:
        return "ERR NO_DISH"
    need = dish["units"] * plates
    if need > state["stock"]:
        return "ERR STOCK"
    if dish["prep_ms"] * plates > store.total_capacity(state):
        return "ERR CAPACITY"
    revenue = dish["price"] * plates
    cost = need * store.UNIT_COST
    state["stock"] -= need
    state["cash"] += revenue
    state["revenue"] += revenue
    state["plates"] += plates
    state["cost"] += cost
    dish["plates"] += plates
    dish["revenue"] += revenue
    dish["cost"] += cost
    return "OK SERVE %s %d %d" % (name, plates, revenue)


def drop_dish(state, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    name = parse_name(args[0])
    if name is None:
        return "ERR SYNTAX"
    index = -1
    for pos, dish in enumerate(state["dishes"]):
        if dish["name"] == name:
            index = pos
            break
    if index < 0:
        return "ERR NO_DISH"
    del state["dishes"][index]
    return "OK DROP " + name


def close_tick(state):
    wages = store.total_wages(state)
    if wages > state["cash"]:
        return "ERR CASH"
    state["cash"] -= wages
    state["stock"] -= state["stock"] // 10
    state["tick"] += 1
    return "OK STEP %d %d" % (state["tick"], state["stock"])
