"""Deterministic weighted ranking with multi-key tie breaking."""

from parser import in_range, lower_ascii, parse_int, valid_text


def item_score(item):
    notes = len(item.notes)
    return item.rating * 100 + item.year + item.bookmark * 30 + item.highlight * 20 + notes * 10


def ordered_items(store, category=None):
    selected = []
    for item in store.all_items():
        if category is not None and lower_ascii(item.category) != lower_ascii(category):
            continue
        selected.append(item)
    selected.sort(
        key=lambda item: (-item_score(item), -item.rating, -item.year, item.ident)
    )
    return selected


def run_rank(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARG"]
    limit = parse_int(args[0])
    if limit is None:
        return ["ERR ARG"]
    if not in_range(limit, 1, 100):
        return ["ERR RANGE"]
    category = None
    if len(args) == 2:
        category = args[1]
        if not valid_text(category, 24):
            return ["ERR ARG"]
    ordered = ordered_items(store, category)
    count = min(limit, len(ordered))
    lines = ["RANK " + str(count)]
    for position in range(count):
        item = ordered[position]
        lines.append(
            "ENTRY {} {} {} {} {}".format(
                position + 1, item.ident, item_score(item), item.rating, item.year
            )
        )
    return lines
