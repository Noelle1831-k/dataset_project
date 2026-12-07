"""Deterministic multi-key ranking for virtual experiments."""

import parser


def rank(store, args):
    """Sort by score descending, then cost ascending, then identifier."""
    if len(args) != 2:
        return ["ERR ARG"]
    field_text, limit_text = args
    only = -1
    if field_text != "ALL":
        only = parser.field_index(field_text)
        if only < 0:
            return ["ERR FIELD"]
    limit = parser.parse_bounded(limit_text, 1, 100)
    if limit is None:
        return ["ERR RANGE"]
    chosen = []
    for item in store.items.values():
        if only >= 0 and item.field != only:
            continue
        chosen.append(item)
    chosen.sort(key=lambda it: (-(it.quality * 100 - it.cost), it.cost, it.id))
    shown = chosen[:limit]
    lines = ["RANK " + str(len(shown))]
    for position, item in enumerate(shown, 1):
        score = item.quality * 100 - item.cost
        lines.append("TOP " + str(position) + " " + item.id + " " + str(score))
    lines.append("END")
    return lines
