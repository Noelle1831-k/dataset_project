"""Deterministic multi-key ordering: size descending, then id ascending."""

def sort_key(record):
    return (-record["size"], record["id"])


def sort_records(records):
    return sorted(records, key=sort_key)


def top_k(store, k):
    ordered = sort_records(store.all_records())
    if k < len(ordered):
        return ordered[:k]
    return ordered


def top_lines(store, k):
    selected = top_k(store, k)
    lines = ["OK %d" % len(selected)]
    for record in selected:
        lines.append("%s %d %s" % (record["id"], record["size"], record["path"]))
    return lines


def rank_of(store, fid):
    ordered = sort_records(store.all_records())
    position = 1
    for record in ordered:
        if record["id"] == fid:
            return position
        position += 1
    return 0
