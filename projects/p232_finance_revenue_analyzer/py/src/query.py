"""Listing, filtering and single-source lookup queries."""

from parser import valid_category, valid_id


def gather(store, category=None):
    """Collect live source records, optionally narrowed by category."""
    rows = []
    for sid in store.ids():
        source = store.get(sid)
        if source is None:
            continue
        if category is not None and source["category"] != category:
            continue
        rows.append(source)
    rows.sort(key=lambda row: row["id"])
    return rows


def list_lines(store, category=None):
    rows = gather(store, category)
    if not rows:
        return ["NONE"]
    lines = []
    for source in rows:
        lines.append("%s %s %d %d" % (source["id"], source["category"], source["total"], source["target"]))
    return lines


def show_lines(store, sid):
    if not valid_id(sid):
        return ["ERR ID"]
    source = store.get(sid)
    if source is None:
        return ["ERR MISS"]
    return [
        "SOURCE %s" % source["id"],
        "CATEGORY %s" % source["category"],
        "TOTAL %d" % source["total"],
        "TARGET %d" % source["target"],
        "BOOKINGS %d" % source["count"],
    ]


def filter_by_category(store, category):
    if not valid_category(category):
        return ["ERR CAT"]
    return list_lines(store, category)
