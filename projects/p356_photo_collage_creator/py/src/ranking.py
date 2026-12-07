"""TOP command: deterministic area-descending, ID-ascending ranking."""

from parser import parse_int
from store import effective_size, tile_area


def ranked_rows(store, minimum):
    candidates = []
    for tile in store.all_tiles():
        area = tile_area(tile)
        if area < minimum:
            continue
        outer_w, outer_h = effective_size(tile)
        candidates.append((area, tile["id"], outer_w, outer_h))
    candidates.sort(key=lambda row: (-row[0], row[1]))
    return candidates


def top(store, tokens):
    if not store.has_canvas():
        return "ERR NO_CANVAS"
    if len(tokens) not in (2, 3):
        return "ERR ARG"
    limit = parse_int(tokens[1])
    if limit is None:
        return "ERR ARG"
    if limit < 0 or limit > 256:
        return "ERR RANGE"
    minimum = 0
    if len(tokens) == 3:
        minimum = parse_int(tokens[2])
        if minimum is None:
            return "ERR ARG"
        if minimum < 0 or minimum > 1000000000:
            return "ERR RANGE"
    rows = ranked_rows(store, minimum)
    visible = rows[:limit]
    lines = ["TOP {}".format(len(visible))]
    position = 1
    for area, tile_id, outer_w, outer_h in visible:
        lines.append("RANK {} {} {} {} {}".format(
            position, tile_id, area, outer_w, outer_h))
        position += 1
    return "\n".join(lines)
