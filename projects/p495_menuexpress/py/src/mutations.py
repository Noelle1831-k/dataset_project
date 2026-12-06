"""State transitions for restaurants, dishes, menus and schedules."""

import history
import parser
import store


def cmd_add_restaurant(st, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    rid = args[0]
    name = args[1]
    eta = parser.parse_int(args[2])
    if not parser.valid_id(rid):
        return "ERR BAD_ID"
    if not parser.valid_name(name):
        return "ERR BAD_NAME"
    if eta is None or eta < 0 or eta > 86400000:
        return "ERR BAD_NUM"
    if store.find_rest(st, rid) is not None:
        return "ERR DUP_RESTAURANT"
    if len(st["rest"]) >= store.MAX_REST:
        return "ERR CAPACITY"
    history.push(st, hist)
    st["rest"].append({"id": rid, "name": name, "eta": eta})
    return "OK RESTAURANT %s %d" % (rid, len(st["rest"]))


def cmd_add_dish(st, hist, args):
    if len(args) != 7:
        return "ERR ARGS"
    rid = args[0]
    did = args[1]
    name = args[2]
    price = parser.parse_int(args[3])
    prep = parser.parse_int(args[4])
    cal = parser.parse_int(args[5])
    tag = args[6]
    if not parser.valid_id(rid) or not parser.valid_id(did):
        return "ERR BAD_ID"
    if not parser.valid_name(name):
        return "ERR BAD_NAME"
    if price is None or price < 1 or price > 1000000:
        return "ERR BAD_NUM"
    if prep is None or prep < 0 or prep > 14400000:
        return "ERR BAD_NUM"
    if cal is None or cal < 0 or cal > 5000:
        return "ERR BAD_NUM"
    if not parser.valid_tag(tag):
        return "ERR BAD_TAG"
    if store.find_rest(st, rid) is None:
        return "ERR NO_RESTAURANT"
    if store.find_dish(st, did) is not None:
        return "ERR DUP_DISH"
    if len(st["dish"]) >= store.MAX_DISH:
        return "ERR CAPACITY"
    history.push(st, hist)
    st["dish"].append({"id": did, "rid": rid, "name": name, "price": price,
                       "prep": prep, "cal": cal, "tag": tag})
    return "OK DISH %s %s %d" % (did, rid, store.dish_count_of(st, rid))


def cmd_menu_add(st, hist, args):
    if len(args) != 4:
        return "ERR ARGS"
    mid = args[0]
    rid = args[1]
    did = args[2]
    qty = parser.parse_int(args[3])
    if not parser.valid_id(mid) or not parser.valid_id(rid) or not parser.valid_id(did):
        return "ERR BAD_ID"
    if qty is None or qty < 1 or qty > store.MAX_QTY:
        return "ERR BAD_NUM"
    if store.find_rest(st, rid) is None:
        return "ERR NO_RESTAURANT"
    dish = store.find_dish(st, did)
    if dish is None:
        return "ERR NO_DISH"
    if dish["rid"] != rid:
        return "ERR DISH_MISMATCH"
    menu = store.find_menu(st, mid)
    if menu is not None and menu["rid"] != rid:
        return "ERR MENU_CONFLICT"
    if menu is None and len(st["menu"]) >= store.MAX_MENU:
        return "ERR CAPACITY"
    line = None if menu is None else store.find_line(menu, did)
    if line is None and menu is not None and len(menu["lines"]) >= store.MAX_LINE:
        return "ERR CAPACITY"
    wanted = qty if line is None else line["qty"] + qty
    if wanted > store.MAX_QTY:
        wanted = store.MAX_QTY
    history.push(st, hist)
    if menu is None:
        menu = {"id": mid, "rid": rid, "lines": [], "sched": None}
        st["menu"].append(menu)
    if line is None:
        menu["lines"].append({"did": did, "qty": wanted})
    else:
        line["qty"] = wanted
    return "OK MENU %s %s %d %d" % (mid, did, wanted, len(menu["lines"]))


def cmd_menu_drop(st, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    mid = args[0]
    did = args[1]
    if not parser.valid_id(mid) or not parser.valid_id(did):
        return "ERR BAD_ID"
    menu = store.find_menu(st, mid)
    if menu is None:
        return "ERR NO_MENU"
    line = store.find_line(menu, did)
    if line is None:
        return "ERR NO_LINE"
    history.push(st, hist)
    menu["lines"].remove(line)
    return "OK DROP %s %s %d" % (mid, did, len(menu["lines"]))


def cmd_schedule(st, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    mid = args[0]
    mode = args[1]
    slot = parser.parse_int(args[2])
    if not parser.valid_id(mid):
        return "ERR BAD_ID"
    if not parser.valid_mode(mode):
        return "ERR BAD_MODE"
    if slot is None or slot < 0 or slot > 604800000:
        return "ERR BAD_NUM"
    menu = store.find_menu(st, mid)
    if menu is None:
        return "ERR NO_MENU"
    if len(menu["lines"]) == 0:
        return "ERR EMPTY_MENU"
    rest = store.find_rest(st, menu["rid"])
    subtotal = store.menu_subtotal(st, menu)
    fee = 0
    if mode == "delivery":
        fee = 300 + (subtotal * 5) // 100
        if fee > 900:
            fee = 900
    tax = (subtotal * 875) // 10000
    total = subtotal + fee + tax
    peak = 0
    for line in menu["lines"]:
        dish = store.find_dish(st, line["did"])
        if dish is not None and dish["prep"] > peak:
            peak = dish["prep"]
    prep = rest["eta"] + peak
    if mode == "delivery":
        prep += 600
    ready = slot + prep
    history.push(st, hist)
    menu["sched"] = {"mode": mode, "slot": slot, "fee": fee, "tax": tax,
                     "total": total, "prep": prep, "ready": ready}
    return "OK SCHEDULE %s %s %d %d %d %d %d %d" % (
        mid, mode, slot, fee, tax, total, prep, ready)
