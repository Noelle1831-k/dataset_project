"""Create / update / delete state transitions with invariant checks."""

from parser import (
    MAX_BYTES,
    MAX_FLAGS,
    MAX_ID,
    MAX_PORT,
    classify_error,
    expect_count,
    is_name,
    parse_bounded,
)
from store import make_flow, risk_score


def _reject(tokens, index, low, high):
    return (classify_error(tokens, index, low, high), None, 0)


def add_flow(store, journal, tokens):
    if not expect_count(tokens, 7):
        return ("ERR ARGS", None, 0)
    flow_id = parse_bounded(tokens, 1, 1, MAX_ID)
    if flow_id is None:
        return _reject(tokens, 1, 1, MAX_ID)
    src = tokens[2]
    if not is_name(src):
        return ("ERR NAME", None, 0)
    dst = tokens[3]
    if not is_name(dst):
        return ("ERR NAME", None, 0)
    port = parse_bounded(tokens, 4, 1, MAX_PORT)
    if port is None:
        return _reject(tokens, 4, 1, MAX_PORT)
    nbytes = parse_bounded(tokens, 5, 0, MAX_BYTES)
    if nbytes is None:
        return _reject(tokens, 5, 0, MAX_BYTES)
    flags = parse_bounded(tokens, 6, 0, MAX_FLAGS)
    if flags is None:
        return _reject(tokens, 6, 0, MAX_FLAGS)
    if store.has(flow_id):
        return ("ERR DUP", None, 0)
    flow = make_flow(flow_id, src, dst, port, nbytes, flags)
    store.insert(flow)
    journal.record_add(flow)
    return (None, flow_id, risk_score(flow))


def update_flow(store, journal, tokens):
    if not expect_count(tokens, 4):
        return ("ERR ARGS", None, 0)
    flow_id = parse_bounded(tokens, 1, 1, MAX_ID)
    if flow_id is None:
        return _reject(tokens, 1, 1, MAX_ID)
    flow = store.get(flow_id)
    if flow is None:
        return ("ERR NOENT", None, 0)
    nbytes = parse_bounded(tokens, 2, 0, MAX_BYTES)
    if nbytes is None:
        return _reject(tokens, 2, 0, MAX_BYTES)
    flags = parse_bounded(tokens, 3, 0, MAX_FLAGS)
    if flags is None:
        return _reject(tokens, 3, 0, MAX_FLAGS)
    journal.record_update(flow_id, flow["bytes"], flow["flags"])
    flow["bytes"] = nbytes
    flow["flags"] = flags
    return (None, flow_id, risk_score(flow))


def delete_flow(store, journal, tokens):
    if not expect_count(tokens, 2):
        return ("ERR ARGS", None, 0)
    flow_id = parse_bounded(tokens, 1, 1, MAX_ID)
    if flow_id is None:
        return _reject(tokens, 1, 1, MAX_ID)
    flow = store.get(flow_id)
    if flow is None:
        return ("ERR NOENT", None, 0)
    journal.record_delete(flow)
    store.remove(flow_id)
    return (None, flow_id, 0)
