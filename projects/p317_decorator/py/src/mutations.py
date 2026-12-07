"""State transitions with validation, invariant checks and history recording."""


def apply(store, history, command, args):
    if command == "DEF":
        ident, kind, width, height, color = args
        if ident in store.assets:
            return "ERR DUP"
        history.remember(store)
        base = store.add_asset(ident, kind, width, height, color)
        return "OK DEF " + ident + " " + str(base)
    if command == "ADD":
        deco_id, asset_id, x, y, scale = args
        if deco_id in store.decos:
            return "ERR DUP"
        if asset_id not in store.assets:
            return "ERR MISSING"
        history.remember(store)
        value = store.add_deco(deco_id, asset_id, x, y, scale)
        return "OK ADD " + deco_id + " " + str(value)
    if command == "MOVE":
        deco_id, x, y = args
        if deco_id not in store.decos:
            return "ERR MISSING"
        history.remember(store)
        store.move_deco(deco_id, x, y)
        return "OK MOVE " + deco_id + " " + str(x) + " " + str(y)
    if command == "SCALE":
        deco_id, scale = args
        if deco_id not in store.decos:
            return "ERR MISSING"
        history.remember(store)
        value = store.scale_deco(deco_id, scale)
        return "OK SCALE " + deco_id + " " + str(scale) + " " + str(value)
    if command == "DEL":
        deco_id = args[0]
        if deco_id not in store.decos:
            return "ERR MISSING"
        history.remember(store)
        store.delete_deco(deco_id)
        return "OK DEL " + deco_id
    if command == "UNDO":
        count = args[0]
        if not history.undo(store, count):
            return "ERR UNDO"
        return "OK UNDO " + str(count)
    return "ERR CMD"
