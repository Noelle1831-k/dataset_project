"""Predicate filtering, row formatting and the LIST command pipeline."""

from parser import is_token, parse_int, in_range, lower_ascii
from ranking import sort_items, top_k

SORT_KEYS = ("id", "name", "value", "qty", "expires")
MAX_LIMIT = 1000


def parse_list(tokens):
    """Validate LIST <cat> <sort> <limit> <substr> and return a plan dict."""
    if len(tokens) != 4:
        return None
    cat = tokens[0]
    if cat != "ALL" and not is_token(cat):
        return None
    sort_key = lower_ascii(tokens[1])
    if sort_key not in SORT_KEYS:
        return None
    limit = parse_int(tokens[2])
    if not in_range(limit, 1, MAX_LIMIT):
        return None
    substr = tokens[3]
    if substr != "-" and not is_token(substr):
        return None
    return {"cat": cat, "sort": sort_key, "limit": limit, "substr": substr}


def match_category(item, cat):
    if cat == "ALL":
        return True
    return item.cat == cat


def match_name(item, substr):
    """Case-insensitive substring scan; '-' disables the name filter."""
    if substr == "-":
        return True
    return lower_ascii(substr) in lower_ascii(item.name)


def filter_items(store, cat, substr):
    selected = []
    for item in store.all_items():
        if not match_category(item, cat):
            continue
        if not match_name(item, substr):
            continue
        selected.append(item)
    return selected


def format_row(item):
    return "%d %s %s %d %d %d %d %s" % (
        item.item_id, item.name, item.cat, item.qty,
        item.value, item.total(), item.expires, item.status())


def run_list(store, tokens):
    """Produce the ranked listing reply for one LIST command."""
    plan = parse_list(tokens)
    if plan is None:
        return ("ARG", [])
    selected = filter_items(store, plan["cat"], plan["substr"])
    ordered = sort_items(selected, plan["sort"])
    shown = top_k(ordered, plan["limit"])
    out = ["LIST %d" % len(shown)]
    for item in shown:
        out.append(format_row(item))
    return (None, out)
