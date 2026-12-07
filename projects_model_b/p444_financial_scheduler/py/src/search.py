"""Predicate filtering, canonical multi-key ordering and top-K ranking."""

import domain
import lexer

FILTER_KEYS = ("kind", "cycle", "status", "min", "max", "sort", "order", "limit")
SORT_KEYS = ("id", "amount", "day", "name")
DEFAULT_LIMIT = 0
MAX_LIMIT = 256
MAX_TOP = 50


def _keys(pairs, allowed):
    """Reject any key outside the command schema."""
    for key in pairs:
        if key not in allowed:
            return "E_SYNTAX"
    return "OK"


def _enum(pairs, key, allowed, default):
    """Decode a symbolic option with a fixed allowed set."""
    if key not in pairs:
        return "OK", default
    value = pairs[key]
    if value not in allowed:
        return "E_ARG", None
    return "OK", value


def parse_filter(pairs):
    """Validate FILTER options into an explicit configuration dict."""
    code = _keys(pairs, FILTER_KEYS)
    if code != "OK":
        return code, None
    config = {
        "kind": "any", "cycle": "any", "status": "any",
        "min": 0, "max": lexer.INT64_MAX, "sort": "id", "order": "asc",
        "limit": DEFAULT_LIMIT,
    }
    for key in ("kind", "cycle", "status"):
        code, config[key] = _enum(pairs, key, ("any",) + tuple(
            {"kind": domain.KINDS, "cycle": domain.CYCLES, "status": domain.STATUSES}[key]
        ), config[key])
        if code != "OK":
            return code, None
    code, config["sort"] = _enum(pairs, "sort", SORT_KEYS, config["sort"])
    if code != "OK":
        return code, None
    code, config["order"] = _enum(pairs, "order", ("asc", "desc"), config["order"])
    if code != "OK":
        return code, None
    for key in ("min", "max", "limit"):
        if key in pairs:
            code, config[key] = lexer.decode_int(pairs[key])
            if code != "OK":
                return code, None
    if not 0 <= config["limit"] <= MAX_LIMIT:
        return "E_RANGE", None
    return "OK", config


def matches(entry, config):
    """Evaluate inclusive predicates against one entity."""
    if config["kind"] != "any" and entry.kind != config["kind"]:
        return False
    if config["cycle"] != "any" and entry.cycle != config["cycle"]:
        return False
    if config["status"] != "any" and entry.status != config["status"]:
        return False
    return config["min"] <= entry.amount <= config["max"]


def _primary(entry, sort_key):
    """Comparable primary value; names are plain ASCII for parity."""
    if sort_key == "amount":
        return entry.amount
    if sort_key == "day":
        return entry.day
    if sort_key == "name":
        return entry.name
    return entry.entry_id


def sort_entries(entries, sort_key, order):
    """Two-pass stable sort: primary key wins, day/id break every tie."""
    base = sorted(entries, key=lambda entry: (entry.day, entry.entry_id))
    return sorted(base, key=lambda entry: _primary(entry, sort_key), reverse=order == "desc")


def apply_filter(registry, pairs):
    """Run FILTER and render the counted, limited result set."""
    code, config = parse_filter(pairs)
    if code != "OK":
        return code, []
    found = [entry for entry in registry.entries() if matches(entry, config)]
    found = sort_entries(found, config["sort"], config["order"])
    shown = found[:config["limit"]] if config["limit"] else found
    lines = ["COUNT {}".format(len(found)), "ROWS {}".format(len(shown))]
    lines.extend(domain.render_entry(entry) for entry in shown)
    return "OK", lines


def leaderboard(registry, pairs):
    """Rank active obligations by amount with deterministic tie-breaking."""
    code = _keys(pairs, ("k", "kind"))
    if code != "OK":
        return code, []
    if "k" not in pairs:
        return "E_ARG", []
    code, top = lexer.decode_int(pairs["k"])
    if code != "OK":
        return code, []
    if not 1 <= top <= MAX_TOP:
        return "E_RANGE", []
    code, kind = _enum(pairs, "kind", domain.KINDS, domain.KIND_EXPENSE)
    if code != "OK":
        return code, []
    if registry.count() == 0:
        return "E_EMPTY", []
    found = [
        entry for entry in registry.entries()
        if entry.status == domain.STATUS_ACTIVE and entry.kind == kind
    ]
    ranked = sorted(sorted(found, key=lambda entry: (entry.day, entry.entry_id)),
                    key=lambda entry: entry.amount, reverse=True)[:top]
    lines = ["TOP {}".format(len(ranked))]
    for rank, entry in enumerate(ranked, start=1):
        lines.append("RANK {} id={} amount={} day={}".format(
            rank, entry.entry_id, entry.amount, entry.day))
    return "OK", lines
