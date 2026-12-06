"""In-memory revenue source ledger plus the undo frame ring."""

MAX_SOURCES = 2048
MAX_HISTORY = 4096


class Store:
    """Holds the source map, stable insertion order and undo frames."""

    def __init__(self):
        self.sources = {}
        self.order = []
        self.history = []

    def has(self, sid):
        return sid in self.sources

    def get(self, sid):
        return self.sources.get(sid)

    def create(self, sid, category):
        if sid in self.sources:
            return False
        if len(self.order) >= MAX_SOURCES:
            return False
        self.sources[sid] = {
            "id": sid,
            "category": category,
            "target": 0,
            "total": 0,
            "count": 0,
        }
        self.order.append(sid)
        return True

    def remove(self, sid):
        if sid not in self.sources:
            return False
        del self.sources[sid]
        if sid in self.order:
            self.order.remove(sid)
        return True

    def ids(self):
        return list(self.order)

    def size(self):
        return len(self.order)

    def push(self, record):
        if len(self.history) >= MAX_HISTORY:
            self.history.pop(0)
        self.history.append(record)

    def pop(self):
        if not self.history:
            return None
        return self.history.pop()


def new_store():
    return Store()


def id_list(store):
    """Snapshot the current insertion order for read-only scans."""
    return store.ids()
