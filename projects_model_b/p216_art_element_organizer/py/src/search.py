"""Predicate filtering, range scans and ranked leaderboards."""

from lexer import parse_fields, parse_int, valid_kind, valid_text


def parse_filter(tokens):
    """Decode optional kind, tag, min and max predicates."""
    fields, error = parse_fields(tokens, {"kind", "tag", "min", "max"})
    if error is not None:
        return None, error
    criteria = {}
    if "kind" in fields:
        if not valid_kind(fields["kind"]):
            return None, "ERR ARG"
        criteria["kind"] = fields["kind"]
    if "tag" in fields:
        if not valid_text(fields["tag"]):
            return None, "ERR ARG"
        criteria["tag"] = fields["tag"]
    if "min" in fields:
        value, error = parse_int(fields["min"], 0, 1000)
        if error is not None:
            return None, error
        criteria["min"] = value
    if "max" in fields:
        value, error = parse_int(fields["max"], 0, 1000)
        if error is not None:
            return None, error
        criteria["max"] = value
    if "min" in criteria and "max" in criteria:
        if criteria["min"] > criteria["max"]:
            return None, "ERR RANGE"
    return criteria, None


def matches(element, criteria):
    """Apply all active predicates with short-circuit checks."""
    kind = criteria.get("kind")
    if kind is not None and element.kind != kind:
        return False
    tag = criteria.get("tag")
    if tag is not None and element.tag != tag:
        return False
    if criteria.get("min") is not None and element.weight < criteria["min"]:
        return False
    if criteria.get("max") is not None and element.weight > criteria["max"]:
        return False
    return True


def filter_elements(elements, criteria):
    """Scan and sort the matching subset by ascending id."""
    selected = []
    for element in elements:
        if matches(element, criteria):
            selected.append(element)
    selected.sort(key=lambda item: item.ident)
    return selected


def leaderboard(elements, limit):
    """Rank assets by descending weight and ascending id."""
    ranked = sorted(elements, key=lambda item: (-item.weight, item.ident))
    if limit <= 0:
        return []
    return ranked[:limit]
