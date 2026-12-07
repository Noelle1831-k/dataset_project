"""Predicate search, deterministic sorting, and active top-k leaderboards."""
from functools import cmp_to_key

from domain import FILTER_CODES, ink
from lexer import parse_int, split_filter
from metrics import metric_value, render_row

INT_FIELDS = {
    "w": lambda image: image.width,
    "h": lambda image: image.height,
    "bg": lambda image: image.bg,
    "bright": lambda image: image.bright,
    "contrast": lambda image: image.contrast,
    "rev": lambda image: image.revision,
    "texts": lambda image: image.texts,
    "textlen": lambda image: image.textlen,
    "shapes": lambda image: image.shapes,
    "area": lambda image: image.area,
    "ink": ink,
}
SORT_FIELDS = ("id", "w", "h", "bg", "rev", "ink")


def _compare(left, right, field, descending):
    if field == "id":
        if left.id == right.id:
            return 0
        result = -1 if left.id < right.id else 1
        return -result if descending else result
    lv = INT_FIELDS[field](left)
    rv = INT_FIELDS[field](right)
    if lv != rv:
        return (1 if lv > rv else -1) * (-1 if descending else 1)
    return -1 if left.id < right.id else (1 if left.id > right.id else 0)


def _matches(image, terms):
    for field, operator, target in terms:
        if field == "id":
            ok = image.id == target
        elif field == "filter":
            ok = image.filter_name == target
        elif field == "state":
            state = "active" if image.active else "removed"
            ok = state == target
        else:
            value = INT_FIELDS[field](image)
            if operator == "=":
                ok = value == target
            elif operator == "<":
                ok = value < target
            elif operator == "<=":
                ok = value <= target
            elif operator == ">":
                ok = value > target
            else:
                ok = value >= target
        if not ok:
            return False
    return True


def parse_query(tokens):
    """Compile FIND arguments into filters, sort direction, and a limit."""
    terms = []
    sort_field = "id"
    descending = False
    limit = 100
    for token in tokens:
        pair = split_filter(token)
        if pair is None:
            return "ERR SYNTAX", None
        left, operator, right = pair
        if left == "sort":
            pieces = right.split(":")
            if len(pieces) > 2 or not pieces[0] or (len(pieces) == 2 and not pieces[1]):
                return "ERR SYNTAX", None
            sort_field = pieces[0]
            if sort_field not in SORT_FIELDS:
                return "ERR ARG", None
            direction = pieces[1].lower() if len(pieces) == 2 else "asc"
            if direction not in ("asc", "desc"):
                return "ERR ARG", None
            descending = direction == "desc"
            continue
        if left == "limit":
            limit = parse_int(right)
            if limit is None:
                return "ERR TYPE", None
            if limit < 1 or limit > 100:
                return "ERR RANGE", None
            continue
        field = left
        if field == "id":
            if operator != "=":
                return "ERR ARG", None
            terms.append((field, operator, right))
        elif field == "filter":
            value = right.upper()
            if operator != "=" or value not in FILTER_CODES:
                return "ERR ARG", None
            terms.append((field, operator, value))
        elif field == "state":
            value = right.lower()
            if operator != "=" or value not in ("active", "removed"):
                return "ERR ARG", None
            terms.append((field, operator, value))
        elif field in INT_FIELDS:
            value = parse_int(right)
            if value is None:
                return "ERR TYPE", None
            terms.append((field, operator, value))
        else:
            return "ERR ARG", None
    if not any(term[0] == "state" for term in terms):
        terms.append(("state", "=", "active"))
    spec = {"terms": terms, "field": sort_field, "desc": descending, "limit": limit}
    return None, spec


def find(registry, tokens):
    error, spec = parse_query(tokens)
    if error is not None:
        return error
    matched = [image for image in registry.all_items() if _matches(image, spec["terms"])]
    key = cmp_to_key(lambda a, b: _compare(a, b, spec["field"], spec["desc"]))
    matched.sort(key=key)
    shown = matched[:spec["limit"]]
    lines = ["FOUND n=%d" % len(shown)]
    lines.extend(render_row(image) for image in shown)
    return "\n".join(lines)


def rank(registry, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    field = tokens[0].lower()
    if field not in ("w", "h", "rev", "ink"):
        return "ERR ARG"
    count = parse_int(tokens[1])
    if count is None:
        return "ERR TYPE"
    if count < 1 or count > 50:
        return "ERR RANGE"
    images = registry.active_items()
    images.sort(key=cmp_to_key(lambda a, b: _compare(a, b, field, True)))
    lines = ["RANK metric=%s k=%d" % (field, count)]
    for position, image in enumerate(images[:count], 1):
        lines.append("ROW rank=%d id=%s value=%d" % (
            position, image.id, metric_value(image, field)))
    return "\n".join(lines)
