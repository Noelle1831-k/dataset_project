"""Predicate filtering, deterministic multi-key sorting, and top-K ranking."""

from domain import MAX_LINES, TAG_MAX, validate_lang
from lexer import CliError, get_int, reject_unknown

SORT_FIELDS = ("quality", "lines", "id", "title")


def _validate_tag(raw):
    if not raw or len(raw) > TAG_MAX:
        raise CliError("BAD_TAGS")
    if not raw.replace("_", "").replace("-", "").isalnum():
        raise CliError("BAD_TAGS")
    return raw


def parse_filter(fields):
    """Decode FILTER options with documented defaults."""
    reject_unknown(
        fields,
        ("lang", "tag", "min_quality", "max_lines", "sort", "order", "limit"),
    )
    lang = validate_lang(fields["lang"]) if "lang" in fields else None
    tag = _validate_tag(fields["tag"]) if "tag" in fields else None
    low = get_int(fields, "min_quality", 0, 100, 0)
    high = get_int(fields, "max_lines", 0, MAX_LINES, MAX_LINES)
    sort_key = fields.get("sort", "quality")
    if sort_key not in SORT_FIELDS:
        raise CliError("BAD_ARG")
    order = fields.get("order", "desc")
    if order not in ("asc", "desc"):
        raise CliError("BAD_ARG")
    limit = get_int(fields, "limit", 0, 10_000, -1)
    return {
        "lang": lang,
        "tag": tag,
        "min_quality": low,
        "max_lines": high,
        "sort": sort_key,
        "order": order,
        "limit": limit,
    }


def apply_filter(items, query):
    """Return (total_matching, selected_rows) after stable tie-breaking."""
    chosen = []
    for snippet in items:
        if query["lang"] is not None and snippet.lang != query["lang"]:
            continue
        if query["tag"] is not None and query["tag"] not in snippet.tags.split(","):
            continue
        if snippet.quality < query["min_quality"]:
            continue
        if snippet.lines > query["max_lines"]:
            continue
        chosen.append(snippet)
    chosen.sort(key=lambda item: item.ident)
    attribute = "ident" if query["sort"] == "id" else query["sort"]
    chosen.sort(key=lambda item: getattr(item, attribute), reverse=query["order"] == "desc")
    total = len(chosen)
    limit = query["limit"]
    rows = chosen if limit < 0 else chosen[:limit]
    return total, rows


def filter_items(items, fields):
    """Public FILTER entry point."""
    query = parse_filter(fields)
    return apply_filter(items, query)


def leaderboard(items, fields):
    """Rank by quality desc, lines desc, id asc; optional language and limit."""
    reject_unknown(fields, ("lang", "limit"))
    lang = None
    if "lang" in fields and fields["lang"] != "*":
        lang = validate_lang(fields["lang"])
    limit = get_int(fields, "limit", 0, 10_000, 5)
    pool = [item for item in items if lang is None or item.lang == lang]
    pool.sort(key=lambda item: (-item.quality, -item.lines, item.ident))
    return len(pool), pool if limit >= len(pool) else pool[:limit]
