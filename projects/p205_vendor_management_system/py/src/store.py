"""Core vendor container with id indexing and snapshot support."""


class Store:
    def __init__(self):
        self.vendors = {}

    def count(self):
        return len(self.vendors)

    def has(self, vid):
        return vid in self.vendors

    def get(self, vid):
        return self.vendors.get(vid)

    def put(self, vendor):
        self.vendors[vendor["id"]] = vendor

    def remove(self, vid):
        if vid not in self.vendors:
            return False
        del self.vendors[vid]
        return True

    def all_ids(self):
        return sorted(self.vendors.keys())

    def clone_items(self):
        items = []
        for vid in self.all_ids():
            source = self.vendors[vid]
            copy = {
                "id": source["id"],
                "name": source["name"],
                "tier": source["tier"],
                "score": source["score"],
                "spend": source["spend"],
            }
            items.append(copy)
        return items

    def load_items(self, items):
        self.vendors = {}
        for source in items:
            copy = {
                "id": source["id"],
                "name": source["name"],
                "tier": source["tier"],
                "score": source["score"],
                "spend": source["spend"],
            }
            self.vendors[copy["id"]] = copy

    def tier_count(self, tier):
        total = 0
        for vid in self.all_ids():
            if self.vendors[vid]["tier"] == tier:
                total += 1
        return total
