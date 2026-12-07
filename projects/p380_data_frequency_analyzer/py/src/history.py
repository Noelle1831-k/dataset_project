import store

ACT_NEW = 1
ACT_ADD = 2
ACT_DEL = 3
ACT_SET = 4


def push(app, kind, ds_index, slot, old_value, new_value):
    action = {
        "kind": kind,
        "ds": ds_index,
        "slot": slot,
        "old": old_value,
        "new": new_value,
    }
    app.hist.append(action)


def undo_one(app):
    if len(app.hist) == 0:
        return False
    action = app.hist.pop()
    kind = action["kind"]
    ds_index = action["ds"]
    if kind == ACT_NEW:
        store.remove_ds(app, ds_index)
        return True
    if ds_index < 0 or ds_index >= len(app.sets):
        return True
    ds = app.sets[ds_index]
    if kind == ACT_ADD:
        store.remove_at(ds, action["slot"])
    elif kind == ACT_DEL:
        store.insert_at(ds, action["slot"], action["old"])
    elif kind == ACT_SET:
        store.set_at(ds, action["slot"], action["old"])
    return True


def undo_many(app, count):
    if count > len(app.hist):
        return -1
    applied = 0
    while applied < count:
        if not undo_one(app):
            break
        applied += 1
    return applied
