"""Indexed in-memory record repository and aggregate counters."""
class Registry:
    def __init__(self):
        self._records = {}
    def count(self):
        return len(self._records)
    def has(self, rid):
        return rid in self._records
    def get(self, rid):
        return self._records.get(rid)
    def add(self, record):
        if record.rid in self._records:
            return False
        self._records[record.rid] = record
        return True
    def remove(self, rid):
        if rid not in self._records:
            return False
        del self._records[rid]
        return True
    def replace(self, record):
        self._records[record.rid] = record
    def records(self):
        return list(self._records.values())
    def by_symptom(self, symptom):
        return [r for r in self._records.values() if r.symptom == symptom]
