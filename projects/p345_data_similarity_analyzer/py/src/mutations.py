"""State transitions for ADD, DEL and MERGE with capacity invariants."""

from parser import is_valid_id, valid_tokens


def _snapshot(history, kind, ds_id, dataset):
    if dataset is None:
        history.record(kind, ds_id, False, [])
    else:
        history.record(kind, ds_id, True, dataset.copy_tokens())


def do_add(store, history, args):
    """Create or extend a dataset; reject over-capacity calls atomically."""
    if len(args) < 1:
        return ["ERR SYNTAX"]
    ds_id = args[0]
    tokens = args[1:]
    if not is_valid_id(ds_id):
        return ["ERR ARG"]
    if len(tokens) > 0 and not valid_tokens(tokens):
        return ["ERR ARG"]
    dataset = store.get(ds_id)
    if dataset is None:
        if not store.can_create():
            return ["ERR CAP"]
        _snapshot(history, "ADD", ds_id, None)
        dataset = store.create(ds_id)
    else:
        if len(dataset.tokens) + len(tokens) > 64:
            return ["ERR CAP"]
        _snapshot(history, "ADD", ds_id, dataset)
    for token in tokens:
        dataset.tokens.append(token)
    return ["OK %s %d" % (ds_id, dataset.total())]


def do_del(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ds_id = args[0]
    if not is_valid_id(ds_id):
        return ["ERR ARG"]
    dataset = store.get(ds_id)
    if dataset is None:
        return ["ERR NOENT"]
    removed = dataset.total()
    _snapshot(history, "DEL", ds_id, dataset)
    store.remove(ds_id)
    return ["OK %s %d" % (ds_id, removed)]


def do_merge(store, history, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    dst_id = args[0]
    src_id = args[1]
    if not is_valid_id(dst_id) or not is_valid_id(src_id):
        return ["ERR ARG"]
    if dst_id == src_id:
        return ["ERR SAME"]
    dst = store.get(dst_id)
    src = store.get(src_id)
    if dst is None or src is None:
        return ["ERR NOENT"]
    if dst.total() + src.total() > 64:
        return ["ERR CAP"]
    _snapshot(history, "MERGE", dst_id, dst)
    for token in src.tokens:
        dst.tokens.append(token)
    return ["OK %s %d" % (dst_id, dst.total())]


def replace_from_history(store, ds_id, existed, tokens):
    """Apply the inverse of a recorded mutation."""
    if not existed:
        store.remove(ds_id)
        return True
    dataset = store.get(ds_id)
    if dataset is None:
        dataset = store.create(ds_id)
        if dataset is None:
            return False
    dataset.tokens = list(tokens)
    return True
