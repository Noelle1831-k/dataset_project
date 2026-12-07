"""Undo stack holding inverse records for note mutations."""

import store

KIND_CREATE = 0
KIND_EDIT = 1
KIND_DELETE = 2


class History:
    def __init__(self):
        self.records = []
        self.limit = store.MAX_HISTORY

    def is_full(self):
        return len(self.records) >= self.limit

    def depth(self):
        return len(self.records)

    def push_create(self, note):
        if self.is_full():
            return False
        self.records.append({"kind": KIND_CREATE, "snap": note.clone()})
        return True

    def push_edit(self, before):
        if self.is_full():
            return False
        self.records.append({"kind": KIND_EDIT, "snap": before})
        return True

    def push_delete(self, before):
        if self.is_full():
            return False
        self.records.append({"kind": KIND_DELETE, "snap": before})
        return True

    def undo(self, count, state):
        if count <= 0 or count > len(self.records):
            return False
        for _ in range(count):
            record = self.records.pop()
            kind = record["kind"]
            snap = record["snap"]
            if kind == KIND_CREATE:
                state.remove_note(snap.note_id)
            elif kind == KIND_EDIT:
                current = state.get_note(snap.note_id)
                if current is not None:
                    state.restore_fields(current, snap)
            else:
                state.restore_note(snap.clone())
            state.rev += 1
        return True
