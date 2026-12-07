"""State transitions for create, update and delete with history recording."""


def op_add(store, hist, name, size, folder):
    if store.is_full():
        return "ERR LIMIT"
    if store.has_key(name, folder):
        return "ERR DUPLICATE"
    entry = store.create(name, size, folder)
    hist.push(("ADD", entry.eid, entry.name, entry.size, entry.folder))
    return "OK %d" % entry.eid


def op_update(store, hist, eid, size):
    entry = store.get(eid)
    if entry is None:
        return "ERR NOTFOUND"
    previous = entry.size
    store.set_size(eid, size)
    hist.push(("UPD", eid, previous))
    return "OK %d %d" % (eid, size)


def op_delete(store, hist, eid):
    entry = store.get(eid)
    if entry is None:
        return "ERR NOTFOUND"
    snapshot = (entry.eid, entry.name, entry.size, entry.folder)
    store.remove(eid)
    hist.push(("DEL", snapshot[0], snapshot[1], snapshot[2], snapshot[3]))
    return "OK %d" % eid
