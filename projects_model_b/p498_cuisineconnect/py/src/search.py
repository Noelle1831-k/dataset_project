"""Predicate scans and deterministic multi-key ordering."""
from domain import TAGS, total_of
from lexer import LexError, parse_choice, parse_int, reject_unknown

DISH_KEYS = {"type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top"}
ORDER_KEYS = DISH_KEYS | {"status", "mode"}


def _prepare(args, kind):
    """Validate filters and return a normalized query dictionary."""
    reject_unknown(args, DISH_KEYS if kind == "dish" else ORDER_KEYS)
    query = {
        "id": args.get("id"),
        "rest": args.get("rest"),
        "tag": args.get("tag", "").lower() or None,
        "maxprice": parse_int(args, "maxprice", 0, 1000000) if "maxprice" in args else None,
        "minprep": parse_int(args, "minprep", 0, 240) if "minprep" in args else None,
        "top": parse_int(args, "top", 1, 50, False, 50),
        "desc": parse_choice(args, "order", ("asc", "desc"), "asc") == "desc",
    }
    if query["tag"] is not None and query["tag"] not in TAGS:
        raise LexError("BAD_TAG", "tag")
    if kind == "dish":
        query["sort"] = parse_choice(args, "sort", ("price", "prep", "id", "rest"), "id")
    else:
        query["sort"] = parse_choice(args, "sort", ("total", "slot", "qty", "id", "rest"), "id")
    return query


def filter_dishes(registry, args):
    """Select menu dishes by indexed attributes."""
    query = _prepare(args, "dish")
    items = []
    for dish in registry.dish_list():
        if query["id"] is not None and dish.did != query["id"]:
            continue
        if query["rest"] is not None and dish.rest != query["rest"]:
            continue
        if query["tag"] is not None and query["tag"] not in dish.tags:
            continue
        if query["maxprice"] is not None and dish.price > query["maxprice"]:
            continue
        if query["minprep"] is not None and dish.prep < query["minprep"]:
            continue
        items.append(dish)
    return _order_dishes(items, query)


def _order_dishes(items, query):
    """Stable tie-break by id then apply the requested primary direction."""
    items = sorted(items, key=lambda dish: dish.did)
    key = {"price": lambda dish: dish.price, "prep": lambda dish: dish.prep,
           "rest": lambda dish: dish.rest, "id": lambda dish: dish.did}[query["sort"]]
    items.sort(key=key, reverse=query["desc"])
    return items[:query["top"]]


def filter_orders(registry, args):
    """Select orders through dish-backed and order-native predicates."""
    query = _prepare(args, "order")
    status = args.get("status")
    mode = args.get("mode")
    if status is not None and status not in ("active", "cancelled"):
        raise LexError("BAD_CHOICE", "status")
    if mode is not None and mode not in ("delivery", "pickup"):
        raise LexError("BAD_CHOICE", "mode")
    pairs = []
    for order in registry.order_list():
        dish = registry.dishes[order.did]
        if query["id"] is not None and order.oid != query["id"]:
            continue
        if query["rest"] is not None and dish.rest != query["rest"]:
            continue
        if query["tag"] is not None and query["tag"] not in dish.tags:
            continue
        if query["maxprice"] is not None and dish.price > query["maxprice"]:
            continue
        if query["minprep"] is not None and dish.prep < query["minprep"]:
            continue
        if status is not None and order.status != status:
            continue
        if mode is not None and order.mode != mode:
            continue
        pairs.append((order, total_of(order, dish)))
    pairs.sort(key=lambda pair: pair[0].oid)
    key = {"total": lambda pair: pair[1], "slot": lambda pair: pair[0].slot,
           "qty": lambda pair: pair[0].qty, "id": lambda pair: pair[0].oid,
           "rest": lambda pair: registry.dishes[pair[0].did].rest}[query["sort"]]
    pairs.sort(key=key, reverse=query["desc"])
    return [(order, total) for order, total in pairs[:query["top"]]]
