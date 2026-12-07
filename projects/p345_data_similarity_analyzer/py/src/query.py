"""Read-only dataset summaries and catalogue listings."""

from parser import is_valid_id


def summarize(dataset):
    """Return total, unique token count and the lexicographic top token."""
    counts = dataset.token_counts()
    total = dataset.total()
    unique = len(counts)
    best = "-"
    best_count = 0
    for token in sorted(counts.keys()):
        count = counts[token]
        if count > best_count:
            best = token
            best_count = count
    return total, unique, best


def do_get(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ds_id = args[0]
    if not is_valid_id(ds_id):
        return ["ERR ARG"]
    dataset = store.get(ds_id)
    if dataset is None:
        return ["ERR NOENT"]
    total, unique, top = summarize(dataset)
    return ["DATASET %s %d %d %s" % (ds_id, total, unique, top)]


def do_list(store, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    lines = ["COUNT %d" % store.count()]
    for ds_id in store.sorted_ids():
        dataset = store.get(ds_id)
        total, unique, _top = summarize(dataset)
        lines.append("ITEM %s %d %d" % (ds_id, total, unique))
    return lines
