"""Predicate filtering, multi-key sorting and top-K leaderboard ranking."""

from lexer import decode_int, decode_mode

NUMERIC_KEYS = ("contrast", "scale", "seed", "octaves")
SORT_KEYS = ("id",) + NUMERIC_KEYS


def blank_criteria():
    """Neutral filter descriptor: no predicates, id order, no limit."""
    return {"blend": None, "tiling": None, "min_contrast": None,
            "max_contrast": None, "sort": "id", "order": "asc", "limit": 0}


def collect_criteria(fields):
    """Decode raw FILTER arguments into a validated criteria descriptor."""
    crit = blank_criteria()
    for key in ("blend", "tiling", "sort", "order"):
        if key not in fields:
            continue
        value, err = decode_mode(key, fields[key])
        if err is not None:
            return None, err
        crit[key] = value.lower() if key in ("sort", "order") else value
    for key in ("min_contrast", "max_contrast", "limit"):
        if key not in fields:
            continue
        value, err = decode_int(key, fields[key])
        if err is not None:
            return None, err
        crit[key] = value
    low, high = crit["min_contrast"], crit["max_contrast"]
    if low is not None and high is not None and low > high:
        return None, "ARG"
    return crit, None


def matches(tex, crit):
    """Evaluate the conjunction of every active predicate."""
    if crit["blend"] is not None and tex.blend != crit["blend"]:
        return False
    if crit["tiling"] is not None and tex.tiling != crit["tiling"]:
        return False
    if crit["min_contrast"] is not None and tex.contrast < crit["min_contrast"]:
        return False
    if crit["max_contrast"] is not None and tex.contrast > crit["max_contrast"]:
        return False
    return True


def sort_items(items, key, order):
    """Primary key ordering with ascending identifier tie-breaking."""
    if key == "id":
        ordered = sorted(items, key=lambda tex: tex.tid)
        if order == "desc":
            ordered.reverse()
        return ordered
    if order == "desc":
        return sorted(items, key=lambda tex: (-tex.value_of(key), tex.tid))
    return sorted(items, key=lambda tex: (tex.value_of(key), tex.tid))


def select(registry, crit):
    """Filter, sort and truncate the registry contents in one pass."""
    items = [tex for tex in registry.values() if matches(tex, crit)]
    ordered = sort_items(items, crit["sort"], crit["order"])
    if crit["limit"] > 0:
        return ordered[:crit["limit"]]
    return ordered


def top_k(registry, key, k):
    """Leaderboard: descending value, ascending identifier on ties."""
    ordered = sorted(registry.values(), key=lambda tex: (-tex.value_of(key), tex.tid))
    return ordered[:k]


def describe(crit):
    """Human-readable echo of the active predicate set."""
    parts = []
    for key in ("blend", "tiling", "min_contrast", "max_contrast", "sort", "order", "limit"):
        if crit[key] is not None and crit[key] != 0:
            parts.append("%s=%s" % (key, crit[key]))
    return " ".join(parts) if parts else "none"
