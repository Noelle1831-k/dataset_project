"""A last-in-first-out journal of inverse state transitions."""

from store import Entity


class Action:
    def __init__(self, kind, index, entity):
        self.kind = kind
        self.index = index
        self.entity = entity.clone()


class History:
    def __init__(self):
        self.stack = []

    def record_add(self, ident):
        marker = Entity(ident, "", "", 0, 0, "")
        self.stack.append(Action("ADD", -1, marker))

    def record_update(self, index, before):
        self.stack.append(Action("UPDATE", index, before))

    def record_delete(self, index, before):
        self.stack.append(Action("DEL", index, before))

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return None
        action = self.stack.pop()
        if action.kind == "ADD":
            index = store.find_index(action.entity.id)
            if index >= 0:
                store.remove_index(index)
            return "ADD"
        if action.kind == "UPDATE":
            index = store.find_index(action.entity.id)
            if index >= 0:
                store.replace(index, action.entity)
            else:
                store.insert_index(action.index, action.entity)
            return "UPDATE"
        store.insert_index(action.index, action.entity)
        return "DEL"
