"""In-memory threat registry and record container."""

from parser import STATUS_DETECTED


class Threat:
    def __init__(self, ident, name, severity, size, status):
        self.ident = ident
        self.name = name
        self.severity = severity
        self.size = size
        self.status = status

    def copy(self):
        return Threat(self.ident, self.name, self.severity, self.size, self.status)


class Store:
    def __init__(self):
        self.records = {}

    def contains(self, ident):
        return ident in self.records

    def add(self, ident, name, severity, size):
        threat = Threat(ident, name, severity, size, STATUS_DETECTED)
        self.records[ident] = threat
        return threat

    def get(self, ident):
        return self.records.get(ident)

    def drop(self, ident):
        if ident in self.records:
            del self.records[ident]

    def restore(self, threat):
        self.records[threat.ident] = threat.copy()

    def values(self):
        return list(self.records.values())

    def total(self):
        return len(self.records)
