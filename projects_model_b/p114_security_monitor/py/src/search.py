from domain import KINDS, STATES, parse_state, valid_token
from lexer import LexError, bounded_int, require_keys
from metrics import format_node

FILTER_KEYS = ("zone", "kind", "state", "minrisk", "maxrisk", "sort", "order", "limit")


def parse_filter(pairs):
    require_keys(pairs, FILTER_KEYS, ())
    query = {"sort": "id", "order": "asc", "limit": 0}
    if "zone" in pairs:
        if not valid_token(pairs["zone"], 16):
            raise LexError("BAD_VALUE")
        query["zone"] = pairs["zone"]
    if "kind" in pairs:
        kind = pairs["kind"].upper()
        if kind not in KINDS:
            raise LexError("BAD_VALUE")
        query["kind"] = kind
    if "state" in pairs:
        query["state"] = parse_state(pairs["state"])
    if "minrisk" in pairs:
        query["minrisk"] = bounded_int(pairs["minrisk"], "minrisk", 0, 1000)
    if "maxrisk" in pairs:
        query["maxrisk"] = bounded_int(pairs["maxrisk"], "maxrisk", 0, 1000)
    if query.get("minrisk", 0) > query.get("maxrisk", 1000):
        raise LexError("BAD_VALUE")
    if "sort" in pairs:
        if pairs["sort"] not in ("id", "risk", "zone"):
            raise LexError("BAD_VALUE")
        query["sort"] = pairs["sort"]
    if "order" in pairs:
        if pairs["order"] not in ("asc", "desc"):
            raise LexError("BAD_VALUE")
        query["order"] = pairs["order"]
    if "limit" in pairs:
        query["limit"] = bounded_int(pairs["limit"], "limit", 0, 1000)
    return query


def matches(node, query):
    if "zone" in query and node.zone != query["zone"]:
        return False
    if "kind" in query and node.kind != query["kind"]:
        return False
    if "state" in query and node.state != query["state"]:
        return False
    if node.risk < query.get("minrisk", 0) or node.risk > query.get("maxrisk", 1000):
        return False
    return True


def compare_nodes(left, right, field, order):
    if field == "risk":
        a, b = left.risk, right.risk
    elif field == "zone":
        a, b = left.zone, right.zone
    else:
        a, b = left.id, right.id
    if a != b:
        value = -1 if a < b else 1
        return value if order == "asc" else -value
    if left.id == right.id:
        return 0
    return -1 if left.id < right.id else 1


def sort_nodes(nodes, field, order):
    from functools import cmp_to_key
    return sorted(nodes, key=cmp_to_key(lambda a, b: compare_nodes(a, b, field, order)))


def run_filter(registry, pairs):
    query = parse_filter(pairs)
    found = [node for node in registry.all_nodes() if matches(node, query)]
    ordered = sort_nodes(found, query["sort"], query["order"])
    shown = ordered if query["limit"] == 0 else ordered[:query["limit"]]
    lines = ["FILTER matched=%d shown=%d" % (len(ordered), len(shown))]
    return lines + [format_node(node) for node in shown]
