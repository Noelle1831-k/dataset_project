"""Predicate filtering, multi-key ordering and deterministic top-K selection."""
from domain import MEDIA, SORTS
from lexer import LexError, check_keys, parse_int, parse_slug

SEARCH_KEYS = {
    "region", "medium", "tag", "min_score", "max_score",
    "year_from", "year_to", "sort", "limit",
}


def _sort_key(item, mode):
    if mode == "score_desc":
        return (-item.score, item.ident)
    if mode == "score_asc":
        return (item.score, item.ident)
    if mode == "year_asc":
        return (item.year, item.ident)
    return (item.ident,)


def search(registry, fields):
    """Apply indexed narrowing, range predicates and stable top-K ordering."""
    try:
        check_keys(fields, SEARCH_KEYS)
        region = parse_slug(fields["region"]) if "region" in fields else None
        medium = fields.get("medium")
        if medium is not None and medium not in MEDIA:
            raise LexError("medium")
        tag = parse_slug(fields["tag"], 12) if "tag" in fields else None
        low = parse_int(fields["min_score"], 0, 10000) if "min_score" in fields else 0
        high = parse_int(fields["max_score"], 0, 10000) if "max_score" in fields else 10000
        year_low = parse_int(fields["year_from"], 1000, 2100) if "year_from" in fields else 1000
        year_high = parse_int(fields["year_to"], 1000, 2100) if "year_to" in fields else 2100
        mode = fields.get("sort", "id_asc")
        if mode not in SORTS:
            raise LexError("sort")
        limit = parse_int(fields["limit"], 1, 100) if "limit" in fields else 100
        if low > high or year_low > year_high:
            raise LexError("range")
        found = []
        for item in registry.candidates(region, medium):
            if item.score < low or item.score > high:
                continue
            if item.year < year_low or item.year > year_high:
                continue
            if tag is not None and tag not in item.tags:
                continue
            found.append(item)
        found.sort(key=lambda row: _sort_key(row, mode))
        return True, len(found), found[:limit]
    except LexError:
        return False, 0, []
