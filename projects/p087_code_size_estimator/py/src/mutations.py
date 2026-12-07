"""Create, update and delete transitions over the file store."""

from parser import MAX_FILES, parse_add, parse_set, token_ok
from store import make_entry, valid_entry


def apply_add(store, parts):
    err, data = parse_add(parts)
    if err:
        return err
    if store.has(data["id"]):
        return "DUP_ID"
    if store.size() >= MAX_FILES:
        return "CAP"
    entry = make_entry(
        data["id"], data["lang"], data["kind"],
        data["loc"], data["blank"], data["comment"], data["cplx"],
    )
    store.put(entry)
    return None


def apply_set(store, parts):
    err, parsed = parse_set(parts)
    if err:
        return err
    fid, field, value = parsed
    entry = store.get(fid)
    if entry is None:
        return "NO_ID"
    updated = dict(entry)
    updated[field] = value
    if not valid_entry(updated):
        return "RANGE"
    store.put(updated)
    return None


def apply_del(store, parts):
    if len(parts) != 2:
        return "ARGS"
    fid = parts[1]
    if not token_ok(fid):
        return "ID"
    if not store.remove(fid):
        return "NO_ID"
    return None
