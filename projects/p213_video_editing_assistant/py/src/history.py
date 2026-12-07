"""Rollback journal preserving the pre-mutation entity state."""

from store import copy_item


class History:
    def __init__(self):
        self.stack = []

    def push(self, op, item_id, previous):
        snapshot = {
            "op": op,
            "id": item_id,
            "previous": copy_item(previous),
        }
        self.stack.append(snapshot)

    def pop(self):
        if len(self.stack) == 0:
            return None
        return self.stack.pop()

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []


def snapshot_matches(snapshot, op, item_id):
    if snapshot is None:
        return False
    return snapshot["op"] == op and snapshot["id"] == item_id
