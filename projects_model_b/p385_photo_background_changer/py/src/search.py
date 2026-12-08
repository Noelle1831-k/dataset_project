"""Predicate filtering, deterministic multi-key sorting, and top-K limits."""
from domain import BG_STYLES, STATES
from lexer import (CommandError, check_keys, decode_enum, decode_int)

SORTS = ("score", "id", "mask_px")
ORDERS = ("asc", "desc")


def filter_photos(photos, pairs):
    """Apply optional predicates, stable tie-breaking, and a result cap."""
    check_keys(pairs, ("bg_style", "state", "min_score", "max_score",
                       "sort", "order", "limit"))
    min_score = decode_int(pairs.get("min_score", "0"), 0, 10000)
    max_score = decode_int(pairs.get("max_score", "10000"), 0, 10000)
    if min_score > max_score:
        raise CommandError("RANGE")
    style = pairs.get("bg_style")
    state = pairs.get("state")
    sort_key = pairs.get("sort", "id")
    order = pairs.get("order", "asc")
    limit = decode_int(pairs.get("limit", "100"), 0, 100)
    if style is not None:
        style = decode_enum(style, BG_STYLES)
    if state is not None:
        state = decode_enum(state, STATES)
    sort_key = decode_enum(sort_key, SORTS)
    order = decode_enum(order, ORDERS)

    matches = []
    for photo in photos:
        if style is not None and photo.bg_style != style:
            continue
        if state is not None and photo.state != state:
            continue
        if photo.score < min_score or photo.score > max_score:
            continue
        matches.append(photo)

    def rank_key(photo):
        if sort_key == "score":
            primary = photo.score
        elif sort_key == "mask_px":
            primary = photo.mask_px
        else:
            primary = photo.photo_id
        if order == "desc" and sort_key != "id":
            if isinstance(primary, int):
                primary = -primary
        return (primary, photo.photo_id)

    matches.sort(key=rank_key, reverse=(order == "desc" and sort_key == "id"))
    return len(matches), matches[:limit]


def row_line(photo):
    """Canonical compact row representation used by FILTER."""
    return (f"ROW id={photo.photo_id} state={photo.state} "
            f"bg_style={photo.bg_style} score={photo.score} "
            f"mask_px={photo.mask_px}")
