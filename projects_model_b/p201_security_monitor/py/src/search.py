"""Predicate filtering, multi-key ordering and top-K selection."""

import lexer

SORT_KEYS = ("score", "bytes", "id")
ORDERS = ("asc", "desc")
SCORE_MIN = 0
SCORE_MAX = 10000
LIMIT_MAX = 100000


def parse_filter(pairs):
    """Decode and default the FILTER option set."""
    lexer.require_keys(pairs, (), ("proto", "min_score", "max_score", "sort", "order", "limit"))
    proto = lexer.validate_proto(pairs["proto"]) if "proto" in pairs else None
    min_score = lexer.parse_int(pairs["min_score"], SCORE_MIN, SCORE_MAX) if "min_score" in pairs else SCORE_MIN
    max_score = lexer.parse_int(pairs["max_score"], SCORE_MIN, SCORE_MAX) if "max_score" in pairs else SCORE_MAX
    sort_key = pairs.get("sort", "score").lower()
    if sort_key not in SORT_KEYS:
        raise lexer.LexError("BAD_ARG")
    order = pairs.get("order", "desc").lower()
    if order not in ORDERS:
        raise lexer.LexError("BAD_ARG")
    limit = lexer.parse_int(pairs["limit"], 0, LIMIT_MAX) if "limit" in pairs else None
    return {"proto": proto, "min_score": min_score, "max_score": max_score,
            "sort": sort_key, "order": order, "limit": limit}


def matches(flow, query):
    """Single-pass predicate evaluation for one flow."""
    if query["proto"] is not None and flow.proto != query["proto"]:
        return False
    if flow.score < query["min_score"] or flow.score > query["max_score"]:
        return False
    return True


def apply_filter(flows, query):
    """Return matching flows in the requested deterministic order."""
    selected = [flow for flow in flows if matches(flow, query)]
    return sort_flows(selected, query["sort"], query["order"])


def sort_flows(flows, sort_key, order):
    """Sort by the primary key, then always by id ascending."""
    descending = order == "desc"
    if sort_key == "id":
        return sorted(flows, key=lambda flow: flow.flow_id, reverse=descending)
    pick = (lambda flow: flow.nbytes) if sort_key == "bytes" else (lambda flow: flow.score)
    if descending:
        return sorted(flows, key=lambda flow: (-pick(flow), flow.flow_id))
    return sorted(flows, key=lambda flow: (pick(flow), flow.flow_id))


def leaderboard(flows, limit):
    """Top-K by score desc, bytes desc, then id asc."""
    ranked = sorted(flows, key=lambda flow: (-flow.score, -flow.nbytes, flow.flow_id))
    return ranked[:limit]
