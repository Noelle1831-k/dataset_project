"""LIFO action log with inverse replay for deterministic rollback."""

HIST_ADD = 1
HIST_DEL = 2
HIST_DEP = 3
HIST_UNDEP = 4

MAX_HISTORY = 20000


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.entries = []
        self.limit = limit

    def record(self, kind, payload):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append((kind, payload))

    def depth(self):
        return len(self.entries)

    def apply_inverse(self, store, kind, payload):
        if kind == HIST_ADD:
            nid = payload[0]
            store.drop_incident(nid)
            store.drop_node(nid)
            return True
        if kind == HIST_DEL:
            fields, edges = payload
            nid = fields[0]
            node = store.get(nid)
            if node is not None:
                return False
            from store import Node
            store.restore_node(Node(fields[0], fields[1], fields[2], fields[3]))
            for src, dst in edges:
                if store.has_node(src) and store.has_node(dst):
                    store.add_edge(src, dst)
            return True
        if kind == HIST_DEP:
            store.drop_edge(payload[0], payload[1])
            return True
        if kind == HIST_UNDEP:
            if store.has_node(payload[0]) and store.has_node(payload[1]):
                store.add_edge(payload[0], payload[1])
            return True
        return False

    def undo(self, store, count):
        applied = 0
        while applied < count and self.entries:
            kind, payload = self.entries.pop()
            if self.apply_inverse(store, kind, payload):
                applied += 1
        return applied
