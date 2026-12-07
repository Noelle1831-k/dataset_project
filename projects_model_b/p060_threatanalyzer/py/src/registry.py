"""Indexed in-memory threat repository."""
from lexer import LexError

class Registry:
    def __init__(self):
        self._items = {}

    def get(self, threat_id):
        return self._items.get(threat_id)

    def add(self, threat):
        if threat.id in self._items:
            raise LexError("exists")
        self._items[threat.id] = threat

    def put(self, threat):
        self._items[threat.id] = threat

    def remove(self, threat_id):
        if threat_id not in self._items:
            raise LexError("not_found")
        del self._items[threat_id]

    def all(self):
        return list(self._items.values())

    def count(self):
        return len(self._items)
