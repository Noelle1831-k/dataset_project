class LedgerStore:
    def __init__(self):
        self.items = {}

    def reset(self):
        self.items.clear()

    def count(self):
        return len(self.items)

    def find(self, ident):
        return self.items.get(ident)

    def clone_item(self, item):
        if item is None:
            return None
        return {
            "id": item["id"],
            "type": item["type"],
            "amount": item["amount"],
            "category": item["category"],
            "date": item["date"],
        }

    def insert(self, item):
        ident = item["id"]
        if ident in self.items:
            return False
        self.items[ident] = self.clone_item(item)
        return True

    def replace(self, item):
        ident = item["id"]
        if ident not in self.items:
            return False
        self.items[ident] = self.clone_item(item)
        return True

    def remove(self, ident):
        if ident not in self.items:
            return None
        return self.items.pop(ident)

    def restore(self, item):
        if item is None:
            return
        self.items[item["id"]] = self.clone_item(item)

    def snapshot(self):
        result = []
        for ident in sorted(self.items):
            result.append(self.clone_item(self.items[ident]))
        return result

    def category_names(self):
        names = set()
        for item in self.items.values():
            names.add(item["category"])
        return sorted(names)
