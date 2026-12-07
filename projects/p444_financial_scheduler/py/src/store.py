CAPACITY = 2000


class Entry:
    def __init__(self, ident, kind, amount, day, category):
        self.id = ident
        self.kind = kind
        self.amount = amount
        self.day = day
        self.category = category

    def clone(self):
        return Entry(self.id, self.kind, self.amount, self.day, self.category)

    def line(self):
        return f"{self.id} {self.kind} {self.amount} {self.day} {self.category}"


def make_store():
    return {"rows": {}, "capacity": CAPACITY}


def row_count(store):
    return len(store["rows"])


def has_room(store):
    return row_count(store) < store["capacity"]


def find_row(store, ident):
    return store["rows"].get(ident)


def put_row(store, entry):
    store["rows"][entry.id] = entry


def drop_row(store, ident):
    return store["rows"].pop(ident, None)


def all_rows(store):
    return list(store["rows"].values())
