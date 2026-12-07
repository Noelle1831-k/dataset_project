import store
import history
import query


def do_new(app, name, cap):
    if store.find_ds(app, name) >= 0:
        print("ERR EXISTS")
        return
    index = store.create_ds(app, name, cap)
    if index < 0:
        print("ERR LIMIT")
        return
    history.push(app, history.ACT_NEW, index, 0, 0, cap)
    print(f"OK NEW {name} {cap}")


def do_add(app, name, value):
    index = store.find_ds(app, name)
    if index < 0:
        print("ERR NOENT")
        return
    ds = app.sets[index]
    if len(ds.values) >= ds.cap:
        print("ERR CAP")
        return
    slot = len(ds.values)
    ds.values.append(value)
    history.push(app, history.ACT_ADD, index, slot, 0, value)
    print(f"OK ADD {name} {len(ds.values)}")


def do_del(app, name, value):
    index = store.find_ds(app, name)
    if index < 0:
        print("ERR NOENT")
        return
    ds = app.sets[index]
    slot = query.find_first(ds, value)
    if slot < 0:
        print("ERR NOVAL")
        return
    old = store.remove_at(ds, slot)
    history.push(app, history.ACT_DEL, index, slot, old, 0)
    print(f"OK DEL {name} {len(ds.values)}")


def do_set(app, name, slot, value):
    index = store.find_ds(app, name)
    if index < 0:
        print("ERR NOENT")
        return
    ds = app.sets[index]
    if slot < 0 or slot >= len(ds.values):
        print("ERR IDX")
        return
    old = store.set_at(ds, slot, value)
    history.push(app, history.ACT_SET, index, slot, old, value)
    print(f"OK SET {name} {slot} {value}")
