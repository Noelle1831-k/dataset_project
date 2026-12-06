"""Deterministic multi-key ranking with id-ascending tie-breaking."""

from parser import to_int, valid_num_field
from store import field_value


def rank_key(record, field, direction):
    """Build the sort key: value first, id second, both stable."""
    value = field_value(record, field)
    if direction < 0:
        return (-value, record["id"])
    return (value, record["id"])


def order(records, field, direction):
    """Insertion-free stable sort using an explicit comparator loop."""
    keyed = []
    for record in records:
        keyed.append((rank_key(record, field, direction), record))
    keyed.sort(key=lambda pair: pair[0])
    out = []
    for pair in keyed:
        out.append(pair[1])
    return out


def top_k(store, k, field):
    """Top-k records by descending field value, ties broken by ascending id."""
    pool = store.records()
    if not pool:
        return []
    ranked = order(pool, field, -1)
    limit = k
    if limit > len(ranked):
        limit = len(ranked)
    if limit < 0:
        limit = 0
    return ranked[:limit]


def run_rank(store, args):
    """RANK <k> <field> prints '<id> <value>' per selected record."""
    if len(args) != 2:
        return "ERR ARGS"
    k = to_int(args[0])
    field = args[1]
    if k is None:
        return "ERR ARGS"
    if k < 0:
        return "ERR RANGE"
    if not valid_num_field(field):
        return "ERR FIELD"
    picked = top_k(store, k, field)
    if not picked:
        return "NONE"
    lines = []
    for record in picked:
        value = field_value(record, field)
        lines.append(record["id"] + " " + str(value))
    return "\n".join(lines)


def bottom_k(store, k, field):
    """Lowest-k selection, used by analytics outlier probing."""
    pool = store.records()
    ranked = order(pool, field, 1)
    limit = k
    if limit > len(ranked):
        limit = len(ranked)
    if limit < 0:
        limit = 0
    return ranked[:limit]
