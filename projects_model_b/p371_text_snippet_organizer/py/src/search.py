"""Predicate filtering, multi-key sorting and ranked snippet scans."""

from functools import cmp_to_key

from domain import normalize_tags
from lexer import CommandError, TEXT_RE, parse_int, require_keys


def _field_key(item, field):
    """Extract the requested comparable field."""
    if field == "score":
        return item.score
    if field == "title":
        return item.title
    if field == "len":
        return len(item.body)
    return item.id


def _compare(left, right, field, order):
    """Compare by the selected field, then by ascending id as a stable tie."""
    a = _field_key(left, field)
    b = _field_key(right, field)
    if a != b:
        result = -1 if a < b else 1
        return result if order == "asc" else -result
    return -1 if left.id < right.id else (1 if left.id > right.id else 0)


def run_search(items, args):
    """Apply filters and emit a bounded canonical result list."""
    require_keys(args, (), ("tag", "term", "min_len", "max_len", "sort",
                            "order", "limit"))
    min_len = parse_int(args, "min_len", 0, 0, 1000)
    max_len = parse_int(args, "max_len", 1000, 0, 1000)
    limit = parse_int(args, "limit", 20, 0, 100)
    if min_len > max_len:
        raise CommandError("ARG")
    field = args.get("sort", "score").lower()
    if field not in ("score", "id", "title", "len"):
        raise CommandError("ARG")
    order = args.get("order", "desc").lower()
    if order not in ("asc", "desc"):
        raise CommandError("ARG")
    tag = None
    if "tag" in args:
        tags = normalize_tags(args["tag"])
        if len(tags) != 1:
            raise CommandError("ARG")
        tag = tags[0]
    term = ""
    if "term" in args:
        if len(args["term"]) > 24 or not TEXT_RE.fullmatch(args["term"]):
            raise CommandError("ARG")
        term = args["term"].lower()
    rows = []
    for item in items:
        length = len(item.body)
        if length < min_len or length > max_len:
            continue
        if tag is not None and tag not in item.tags:
            continue
        if term:
            haystack = (item.title + " " + item.body + " " + item.desc).lower()
            if term not in haystack:
                continue
        rows.append(item)
    rows.sort(key=cmp_to_key(lambda a, b: _compare(a, b, field, order)))
    chosen = rows[:limit]
    lines = ["RESULT %d" % len(chosen)]
    for item in chosen:
        lines.append("ITEM %s|%d|%d|%s|%s" %
                     (item.id, item.score, len(item.body), item.tags_text(), item.title))
    return lines
