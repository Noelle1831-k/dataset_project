"""Indexed in-memory repository for conversion records."""


class Registry:
    def __init__(self):
        self.records = {}

    def add(self, record):
        if record["id"] in self.records:
            return False
        self.records[record["id"]] = record
        return True

    def get(self, ident):
        return self.records.get(ident)

    def remove(self, ident):
        if ident not in self.records:
            return None
        return self.records.pop(ident)

    def count(self):
        return len(self.records)

    def all_records(self):
        return [self.records[key] for key in sorted(self.records)]

    def snapshot(self):
        return [dict(record) for record in self.records.values()]

    def restore(self, snapshot):
        self.records = {record["id"]: dict(record) for record in snapshot}

    def status_counts(self):
        counts = {"queued": 0, "converted": 0, "failed": 0}
        for record in self.records.values():
            counts[record["status"]] += 1
        return counts

    def kind_counts(self):
        counts = {}
        for record in self.records.values():
            counts[record["kind"]] = counts.get(record["kind"], 0) + 1
        return counts
