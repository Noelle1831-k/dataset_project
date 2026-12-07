MAX_HISTORY = 1024
MAX_VARS = 256


class History:
    def __init__(self):
        self.entries = []

    def record_set(self, store, name):
        self.entries.append({
            "kind": "set",
            "name": name,
            "old_exists": store.contains(name),
            "old_value": store.get(name),
        })

    def record_delete(self, store, name):
        self.entries.append({
            "kind": "delete",
            "name": name,
            "old_exists": True,
            "old_value": store.get(name),
        })

    def depth(self):
        return len(self.entries)

    def undo(self, store):
        if not self.entries:
            return False
        action = self.entries.pop()
        name = action["name"]
        if action["old_exists"]:
            if not store.contains(name) and store.size() >= MAX_VARS:
                return False
            store.set(name, action["old_value"])
        else:
            store.delete(name)
        return True
