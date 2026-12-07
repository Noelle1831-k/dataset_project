from store import Entry, find_row, put_row, drop_row, has_room


def add_entry(store, ident, kind, amount, day, category):
    if find_row(store, ident) is not None:
        return "DUP", None
    if not has_room(store):
        return "CAPACITY", None
    entry = Entry(ident, kind, amount, day, category)
    put_row(store, entry)
    record = {"op": "ADD", "id": ident, "prev": None}
    return "OK", record


def update_entry(store, ident, amount, day, category):
    old = find_row(store, ident)
    if old is None:
        return "NOTFOUND", None
    previous = old.clone()
    old.amount = amount
    old.day = day
    old.category = category
    record = {"op": "UPDATE", "id": ident, "prev": previous}
    return "OK", record


def delete_entry(store, ident):
    old = drop_row(store, ident)
    if old is None:
        return "NOTFOUND", None
    record = {"op": "DELETE", "id": ident, "prev": old}
    return "OK", record
