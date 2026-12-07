"""Predicate filtering and stable id-ordered lab scans."""

import parser


def search(store, args):
    """List experiments matching a field and quality/cost envelope."""
    if len(args) != 3:
        return ["ERR ARG"]
    field_text, min_text, max_text = args
    only = parser.field_index(field_text) if field_text != "ALL" else -1
    if field_text != "ALL" and only < 0:
        return ["ERR FIELD"]
    minimum = parser.parse_bounded(min_text, 0, 100)
    maximum = parser.parse_bounded(max_text, 0, 100000)
    if minimum is None or maximum is None:
        return ["ERR RANGE"]
    matched = []
    for item in store.items.values():
        if only >= 0 and item.field != only:
            continue
        if item.quality < minimum or item.cost > maximum:
            continue
        matched.append(item)
    matched.sort(key=lambda it: it.id)
    lines = ["QUERY " + str(len(matched))]
    for it in matched:
        lines.append("ITEM " + it.id + " " + parser.field_name(it.field) + " " +
                     str(it.quality) + " " + str(it.cost) + " " +
                     str(it.runs) + " " + str(it.last))
    lines.append("END")
    return lines
