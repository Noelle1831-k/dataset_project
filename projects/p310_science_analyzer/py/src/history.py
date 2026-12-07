class Action:
    __slots__ = ("kind", "ident", "item", "old_value")

    def __init__(self, kind, ident, item=None, old_value=0):
        self.kind = kind
        self.ident = ident
        self.item = item
        self.old_value = old_value


class History:
    def __init__(self):
        self._entries = []

    def record_add(self, item):
        self._entries.append(Action("ADD", item.ident, item.copy()))

    def record_update(self, ident, old_value):
        self._entries.append(Action("UPDATE", ident, None, old_value))

    def record_delete(self, item):
        self._entries.append(Action("DEL", item.ident, item.copy()))

    def empty(self):
        return len(self._entries) == 0

    def undo(self, store):
        if not self._entries:
            return None
        action = self._entries.pop()
        if action.kind == "ADD":
            store.remove(action.ident)
        elif action.kind == "UPDATE":
            store.update(action.ident, action.old_value)
        else:
            store.restore(action.item)
        return action

    def depth(self):
        return len(self._entries)
