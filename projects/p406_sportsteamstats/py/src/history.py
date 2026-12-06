"""Undo stack: record inverse operations and replay them."""

import mutations


MAX_HISTORY = 512


class History(object):
    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.entries = []

    def push(self, entry):
        self.entries.append(entry)
        if len(self.entries) > self.limit:
            self.entries = self.entries[1:]

    def size(self):
        return len(self.entries)

    def empty(self):
        return len(self.entries) == 0

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []


def record(app, kind, before, extra=0):
    entry = (kind, before.clone(), extra)
    app.history.push(entry)


def rollback(app):
    entry = app.history.pop()
    if entry is None:
        raise mutations.MutationError("ERR EMPTY")
    kind = entry[0]
    before = entry[1]
    extra = entry[2]
    if kind == "add":
        app.store.remove(before.gid)
        return before.gid
    if kind == "update":
        app.store.replace(before)
        return before.gid
    if kind == "delete":
        app.store.insert(before)
        return before.gid
    if kind == "goal":
        target = app.store.find(before.gid)
        if target is not None:
            target.goals -= extra
            if target.goals < 0:
                target.goals = 0
        return before.gid
    return 0


def replay(app, entries):
    """Rebuild state by applying a preserved list of forward entries."""
    for item in entries:
        kind = item[0]
        payload = item[1]
        if kind == "add":
            mutations.apply_add(app, payload)
        elif kind == "delete":
            app.store.remove(payload.gid)
        elif kind == "goal":
            mutations.apply_goal(app, payload, item[2])
    return len(entries)


def canonical_order(app):
    rows = app.store.all_games()
    ids = []
    for game in rows:
        ids.append(game.gid)
    return ids
