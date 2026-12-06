"""Filtering, listing and substring search over routine records."""

from parser import AppError, need_args


def list_lines(store):
    if store.size() == 0:
        return ["LIST EMPTY"]
    records = store.sorted_by_id()
    records.sort(key=lambda item: (-item.priority, item.duration, item.rid))
    lines = []
    for item in records:
        text = "ITEM %s %s %d %d %d %d %d %d" % (
            item.rid,
            item.name,
            item.duration,
            item.priority,
            item.energy,
            item.ok,
            item.skip,
            item.streak,
        )
        lines.append(text)
    return lines


def search(store, argv):
    need_args(argv, 1)
    needle = argv[0]
    if len(needle) > 32:
        raise AppError("ERR ARGS")
    hits = []
    for item in store.sorted_by_id():
        if needle in item.name:
            hits.append(item.rid)
    if not hits:
        return "SEARCH 0"
    return "SEARCH %d %s" % (len(hits), " ".join(hits))
