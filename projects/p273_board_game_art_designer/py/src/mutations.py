"""State-changing commands and snapshot-backed rollback."""

from parser import parse_add, parse_update, parse_undo
from store import Asset, MAX_ASSETS


def add_asset(store, history, args):
    record, error = parse_add(args)
    if error is not None:
        return [error]
    if store.contains(record["id"]):
        return ["ERR DUP"]
    if store.count() >= MAX_ASSETS:
        return ["ERR FULL"]
    history.push(store.snapshot())
    asset = Asset(record["id"], record["kind"], record["name"],
                  record["palette"], record["complexity"], record["layer"])
    store.insert(asset)
    return ["OK ADD " + str(record["id"])]


def update_asset(store, history, args):
    parsed, error = parse_update(args)
    if error is not None:
        return [error]
    asset_id, palette, complexity, layer = parsed
    current = store.get(asset_id)
    if current is None:
        return ["ERR NOT_FOUND"]
    history.push(store.snapshot())
    changed = Asset(asset_id, current.kind, current.name,
                    palette, complexity, layer)
    store.insert(changed)
    return ["OK UPDATE " + str(asset_id)]


def delete_asset(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    from parser import parse_int, in_range, MAX_ID
    asset_id = parse_int(args[0])
    if not in_range(asset_id, 1, MAX_ID):
        return ["ERR ID"]
    if not store.contains(asset_id):
        return ["ERR NOT_FOUND"]
    history.push(store.snapshot())
    store.remove(asset_id)
    return ["OK DELETE " + str(asset_id)]


def undo_commands(store, history, args):
    count, error = parse_undo(args)
    if error is not None:
        return [error]
    if history.is_empty():
        return ["ERR NO_HISTORY"]
    restored = 0
    while restored < count and not history.is_empty():
        snapshot = history.pop()
        store.restore(snapshot)
        restored += 1
    return ["OK UNDO " + str(restored) + " " + str(history.remaining())]
