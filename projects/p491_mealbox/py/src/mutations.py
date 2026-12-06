"""State transitions: catalog inserts, box creation, pick/drop, confirm, cancel."""

import history
import parser
import store

BP_TABLE = (0, 0, 500, 800, 1000)
PACK_MINUTES = 15
SLOT_MINUTES = 120
MAX_SLOTS = 6


def add_dish(state, toks):
    """Validate and insert a catalog dish; return an error code or None."""
    if not parser.check_arity(toks, 6):
        return "ARGS"
    dish_id = parser.parse_int(toks[1])
    if not parser.in_range(dish_id, 1, parser.MAX_ID):
        return "RANGE" if dish_id is not None else "ARGS"
    if not parser.is_name(toks[2]):
        return "ARGS"
    prep = parser.parse_int(toks[3])
    price = parser.parse_int(toks[4])
    cals = parser.parse_int(toks[5])
    if prep is None or price is None or cals is None:
        return "ARGS"
    if prep < 0 or prep > parser.MAX_PREP:
        return "RANGE"
    if price < 1 or price > parser.MAX_PRICE:
        return "RANGE"
    if cals < 0 or cals > parser.MAX_CALS:
        return "RANGE"
    if store.find_dish(state, dish_id) is not None:
        return "DUP_DISH"
    if not store.dish_capacity(state):
        return "CAP"
    state["dishes"].append(store.make_dish(dish_id, toks[2], prep, price, cals))
    history.record(state, {"kind": "DISH", "a": dish_id, "b": 0, "index": -1})
    return None


def add_box(state, toks):
    """Create an OPEN box for a user and delivery day."""
    if not parser.check_arity(toks, 4):
        return "ARGS"
    box_id = parser.parse_int(toks[1])
    if box_id is None:
        return "ARGS"
    if box_id < 1 or box_id > parser.MAX_ID:
        return "RANGE"
    if not parser.is_name(toks[2]):
        return "ARGS"
    day = parser.parse_int(toks[3])
    if day is None:
        return "ARGS"
    if day < 0 or day > parser.MAX_DAY:
        return "RANGE"
    if store.find_box(state, box_id) is not None:
        return "DUP_BOX"
    if not store.box_capacity(state):
        return "CAP"
    state["boxes"].append(store.make_box(box_id, toks[2], day))
    history.record(state, {"kind": "BOX", "a": box_id, "b": 0, "index": -1})
    return None


def pick_dish(state, toks):
    """Attach one dish to an OPEN box, keeping insertion order for undo."""
    if not parser.check_arity(toks, 3):
        return "ARGS"
    box_id = parser.parse_int(toks[1])
    dish_id = parser.parse_int(toks[2])
    if box_id is None or dish_id is None:
        return "ARGS"
    box = store.find_box(state, box_id)
    if box is None:
        return "NOBOX"
    if store.find_dish(state, dish_id) is None:
        return "NODISH"
    if box["status"] != store.STATUS_OPEN:
        return "BOX_STATE"
    if store.pick_index(box, dish_id) >= 0:
        return "DUP_PICK"
    if len(box["picks"]) >= store.MAX_PICKS:
        return "CAP"
    index = len(box["picks"])
    box["picks"].append(dish_id)
    history.record(state, {"kind": "PICK", "a": box_id, "b": dish_id, "index": index})
    return None


def drop_dish(state, toks):
    """Detach a dish from an OPEN box and remember its former position."""
    if not parser.check_arity(toks, 3):
        return "ARGS"
    box_id = parser.parse_int(toks[1])
    dish_id = parser.parse_int(toks[2])
    if box_id is None or dish_id is None:
        return "ARGS"
    box = store.find_box(state, box_id)
    if box is None:
        return "NOBOX"
    if store.find_dish(state, dish_id) is None:
        return "NODISH"
    if box["status"] != store.STATUS_OPEN:
        return "BOX_STATE"
    index = store.pick_index(box, dish_id)
    if index < 0:
        return "NO_PICK"
    del box["picks"][index]
    history.record(state, {"kind": "DROP", "a": box_id, "b": dish_id, "index": index})
    return None


def confirm_box(state, toks):
    """Price, discount and schedule an OPEN box, then lock it as CONFIRMED."""
    if not parser.check_arity(toks, 2):
        return "ARGS"
    box_id = parser.parse_int(toks[1])
    if box_id is None:
        return "ARGS"
    box = store.find_box(state, box_id)
    if box is None:
        return "NOBOX"
    if box["status"] != store.STATUS_OPEN:
        return "BOX_STATE"
    count = len(box["picks"])
    if count < 2:
        return "TOOFEW"
    subtotal = 0
    prep_total = 0
    for dish_id in box["picks"]:
        dish = store.find_dish(state, dish_id)
        if dish is None:
            return "NODISH"
        subtotal += dish["price"]
        prep_total += dish["prep"]
    basis = BP_TABLE[count]
    discount = (subtotal * basis) // 10000
    total = subtotal - discount
    effective = prep_total + PACK_MINUTES * count
    slot = (effective + SLOT_MINUTES - 1) // SLOT_MINUTES
    if slot < 1:
        slot = 1
    if slot > MAX_SLOTS:
        return "SLOT"
    history.record(state, {
        "kind": "CONFIRM",
        "a": box_id,
        "b": 0,
        "index": -1,
        "prev_status": box["status"],
        "prev_subtotal": box["subtotal"],
        "prev_total": box["total"],
        "prev_slot": box["slot"],
    })
    box["status"] = store.STATUS_CONFIRMED
    box["subtotal"] = subtotal
    box["total"] = total
    box["prep"] = prep_total
    box["slot"] = slot
    return None


def cancel_box(state, toks):
    """Cancel a CONFIRMED box while retaining its priced snapshot for undo."""
    if not parser.check_arity(toks, 2):
        return "ARGS"
    box_id = parser.parse_int(toks[1])
    if box_id is None:
        return "ARGS"
    box = store.find_box(state, box_id)
    if box is None:
        return "NOBOX"
    if box["status"] != store.STATUS_CONFIRMED:
        return "BOX_STATE"
    history.record(state, {
        "kind": "CANCEL",
        "a": box_id,
        "b": 0,
        "index": -1,
        "prev_status": box["status"],
        "prev_subtotal": box["subtotal"],
        "prev_total": box["total"],
        "prev_slot": box["slot"],
    })
    box["status"] = store.STATUS_CANCELLED
    box["total"] = 0
    return None
