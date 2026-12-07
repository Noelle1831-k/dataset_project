"""Deterministic nearest-neighbour ranking over similarity scores."""

from parser import is_valid_id, parse_uint, parse_metric
from analytics import sim_score


def nearest(store, ds_id, limit, metric):
    """Rank every other dataset by score descending, then id ascending."""
    source = store.get(ds_id)
    rows = []
    for other_id in store.sorted_ids():
        if other_id == ds_id:
            continue
        score = sim_score(source, store.get(other_id), metric)
        rows.append((-score, other_id, score))
    rows.sort()
    count = min(limit, len(rows))
    lines = ["NEAR %d" % count]
    for index in range(count):
        _neg, other_id, score = rows[index]
        lines.append("RANK %d %s %d" % (index + 1, other_id, score))
    return lines


def do_near(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    ds_id = args[0]
    if not is_valid_id(ds_id):
        return ["ERR ARG"]
    limit = parse_uint(args[1])
    if limit is None or limit < 1 or limit > 64:
        return ["ERR ARG"]
    metric = parse_metric(args[2])
    if metric is None:
        return ["ERR ARG"]
    if store.get(ds_id) is None:
        return ["ERR NOENT"]
    return nearest(store, ds_id, limit, metric)
