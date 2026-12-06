"""LIFO undo journal: record mutations and replay their inverse transition."""

KIND_LABEL = {
    "RESTAURANT": "RESTAURANT",
    "DISH": "DISH",
    "USER": "USER",
    "ORDER": "ORDER",
    "CANCEL": "CANCEL",
}


class History:
    def __init__(self):
        self.entries = []

    def record(self, kind, ident, payload=None):
        self.entries.append({"kind": kind, "id": ident, "payload": payload})

    def size(self):
        return len(self.entries)

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def undo(self, store):
        if len(self.entries) == 0:
            return ("EMPTY_HISTORY", "")
        entry = self.entries[-1]
        kind = entry["kind"]
        if kind == "RESTAURANT":
            rid = entry["id"]
            for dish in store.dishes:
                if dish.rid == rid:
                    return ("UNDO_BLOCKED", "")
            house = store.restaurant(rid)
            if house is None:
                return ("UNDO_BLOCKED", "")
            store.restaurants.remove(house)
        elif kind == "DISH":
            did = entry["id"]
            if len(store.orders_of_dish(did)) > 0:
                return ("UNDO_BLOCKED", "")
            dish = store.dish(did)
            if dish is None:
                return ("UNDO_BLOCKED", "")
            store.dishes.remove(dish)
        elif kind == "USER":
            uid = entry["id"]
            if len(store.orders_of_user(uid)) > 0:
                return ("UNDO_BLOCKED", "")
            user = store.user(uid)
            if user is None:
                return ("UNDO_BLOCKED", "")
            store.users.remove(user)
        elif kind == "ORDER":
            oid = entry["id"]
            if store.order(oid) is None:
                return ("UNDO_BLOCKED", "")
            store.drop_order(oid)
        elif kind == "CANCEL":
            record = entry["payload"]
            if record is None:
                return ("UNDO_BLOCKED", "")
            house = store.restaurant(record.rid)
            if house is not None and store.active_at(record.rid) >= house.capacity:
                return ("UNDO_BLOCKED", "")
            store.orders.append(record)
        else:
            return ("UNDO_BLOCKED", "")
        self.entries.pop()
        return (None, "OK UNDO %s %s" % (KIND_LABEL[kind], entry["id"]))
