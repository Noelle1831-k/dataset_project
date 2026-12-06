"""Entity container, capacity guard and lookup indexing."""

CAPACITY = 2048


class Receipt:
    def __init__(self, rid, date, merchant, amount, category):
        self.rid = rid
        self.date = date
        self.merchant = merchant
        self.amount = amount
        self.category = category

    def clone(self):
        return Receipt(self.rid, self.date, self.merchant,
                       self.amount, self.category)


class Store:
    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def full(self):
        return len(self.items) >= CAPACITY

    def has(self, rid):
        return rid in self.items

    def get(self, rid):
        return self.items.get(rid)

    def insert(self, receipt):
        if self.full():
            return False
        self.items[receipt.rid] = receipt
        return True

    def insert_new(self, rid, date, merchant, amount, category):
        receipt = Receipt(rid, date, merchant, amount, category)
        self.items[rid] = receipt
        return receipt

    def restore(self, snapshot):
        if snapshot.rid not in self.items and not self.full():
            self.items[snapshot.rid] = snapshot.clone()

    def remove(self, rid):
        if rid not in self.items:
            return None
        return self.items.pop(rid)

    def ids(self):
        return sorted(self.items.keys())

    def all_items(self):
        return [self.items[rid] for rid in self.ids()]
