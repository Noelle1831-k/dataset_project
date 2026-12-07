"""Predicate filtering, multi-key ordering and Top-K selection."""
from domain import GRADE_RANK
from lexer import LexError, ensure_keys, parse_choice, parse_int

FILTER_KEYS = ("lang", "grade", "risk_min", "risk_max", "cyclo_min",
               "cyclo_max", "depth_min", "depth_max", "dup_min", "dup_max",
               "sort", "order", "limit")
SORT_KEYS = ("id", "risk", "grade", "loc", "cyclo", "depth", "dup")
LEADER_METRICS = ("risk", "loc", "cyclo", "depth", "dup")


def _bound(pairs, key, high):
    if key not in pairs:
        return None
    return parse_int(pairs[key], 0, high, key)


def build_filter(pairs):
    """Decode FILTER arguments into a predicate and ordering record."""
    ensure_keys(pairs, FILTER_KEYS)
    criteria = {"lang": None, "grade": None, "sort": "id", "order": "asc",
                "limit": 0}
    if "lang" in pairs:
        criteria["lang"] = parse_choice(pairs["lang"], ("c", "cpp", "js", "py"),
                                        "lang")
    if "grade" in pairs:
        grade = pairs["grade"].upper()
        if grade not in GRADE_RANK:
            raise LexError("ARG")
        criteria["grade"] = grade
    for field in ("risk", "cyclo", "depth", "dup"):
        low_key = field + "_min"
        high_key = field + "_max"
        top = 10000 if field in ("risk", "cyclo") else 1000
        criteria[low_key] = _bound(pairs, low_key, top)
        criteria[high_key] = _bound(pairs, high_key, top)
        low = criteria[low_key]
        high = criteria[high_key]
        if low is not None and high is not None and low > high:
            raise LexError("ARG")
    criteria["sort"] = parse_choice(pairs.get("sort", "id"), SORT_KEYS, "sort")
    criteria["order"] = parse_choice(pairs.get("order", "asc"),
                                     ("asc", "desc"), "order")
    criteria["limit"] = parse_int(pairs.get("limit", "0"), 0, 1000, "limit")
    return criteria


def build_leaderboard(pairs):
    """Decode metric, depth and direction for LEADERBOARD."""
    ensure_keys(pairs, ("metric", "top", "order"))
    metric = parse_choice(pairs.get("metric", "risk"), LEADER_METRICS, "metric")
    top = parse_int(pairs.get("top", "3"), 1, 100, "top")
    order = parse_choice(pairs.get("order", "desc"), ("asc", "desc"), "order")
    return metric, top, order


def sort_value(snippet, key):
    """Return the homogeneous primary sort value for a snippet."""
    if key == "id":
        return snippet.ident
    if key == "lang":
        return snippet.lang
    if key == "grade":
        return GRADE_RANK[snippet.grade]
    return getattr(snippet, key)


def matches(snippet, criteria):
    """Evaluate all optional predicates without short-circuit hazards."""
    if criteria["lang"] is not None and snippet.lang != criteria["lang"]:
        return False
    if criteria["grade"] is not None and snippet.grade != criteria["grade"]:
        return False
    for field in ("risk", "cyclo", "depth", "dup"):
        low = criteria[field + "_min"]
        high = criteria[field + "_max"]
        value = getattr(snippet, field)
        if low is not None and value < low:
            return False
        if high is not None and value > high:
            return False
    return True


def order_items(items, key, direction):
    """Primary sort with ascending id as the permanent tie-break."""
    if key == "id":
        return sorted(items, key=lambda item: item.ident,
                      reverse=direction == "desc")
    stable = sorted(items, key=lambda item: item.ident)
    return sorted(stable, key=lambda item: sort_value(item, key),
                  reverse=direction == "desc")


def filter_items(items, criteria):
    chosen = [item for item in items if matches(item, criteria)]
    chosen = order_items(chosen, criteria["sort"], criteria["order"])
    if criteria["limit"] > 0:
        chosen = chosen[:criteria["limit"]]
    return chosen


def ranked_items(items, metric, direction, top):
    ordered = order_items(items, metric, direction)
    return ordered[:top]
