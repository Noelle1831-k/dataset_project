class Store:
    def __init__(self):
        self.records = {}

    def exists(self, record_id):
        return record_id in self.records

    def get(self, record_id):
        return self.records.get(record_id)

    def add(self, record):
        self.records[record["id"]] = dict(record)

    def update(self, record):
        if record["id"] in self.records:
            self.records[record["id"]] = dict(record)
            return True
        return False

    def remove(self, record_id):
        if record_id in self.records:
            del self.records[record_id]
            return True
        return False

    def all_records(self):
        return [dict(self.records[key]) for key in sorted(self.records.keys())]

    def count(self):
        total = 0
        for _ in self.records:
            total += 1
        return total

    def empty_copy(self):
        clone = Store()
        for record in self.all_records():
            clone.add(record)
        return clone
