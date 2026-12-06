"""Inverse-action journal that powers the UNDO command."""

KIND_ADD = "ADD"
KIND_UPDATE = "UPDATE"
KIND_DEL = "DEL"
KIND_BOOK = "BOOK"
HISTORY_LIMIT = 600


class Entry:
    def __init__(self, kind):
        self.kind = kind
        self.pid = ""
        self.other = ""
        self.field = ""
        self.old_int = 0
        self.old_str = ""
        self.old_start = 0
        self.old_end = 0
        self.sid = 0


def make_add(pid):
    entry = Entry(KIND_ADD)
    entry.pid = pid
    return entry


def make_update(pid, field, old_int, old_str, old_start, old_end):
    entry = Entry(KIND_UPDATE)
    entry.pid = pid
    entry.field = field
    entry.old_int = old_int
    entry.old_str = old_str
    entry.old_start = old_start
    entry.old_end = old_end
    return entry


def make_delete(player):
    entry = Entry(KIND_DEL)
    entry.pid = player.pid
    entry.old_str = player.sport
    entry.old_int = player.skill
    entry.old_start = player.start
    entry.old_end = player.end
    return entry


def make_book(sid, first, second):
    entry = Entry(KIND_BOOK)
    entry.sid = sid
    entry.pid = first
    entry.other = second
    return entry


class History:
    def __init__(self):
        self.entries = []

    def push(self, entry):
        if len(self.entries) >= HISTORY_LIMIT:
            self.entries.pop(0)
        self.entries.append(entry)

    def undo(self, store):
        if not self.entries:
            return "ERR EMPTY_HISTORY"
        entry = self.entries.pop()
        if entry.kind == KIND_ADD:
            store.remove_player(entry.pid)
            return "OK UNDO ADD"
        if entry.kind == KIND_UPDATE:
            player = store.find(entry.pid)
            if player is None:
                return "ERR NO_ID"
            if entry.field == "skill":
                player.skill = entry.old_int
            elif entry.field == "sport":
                player.sport = entry.old_str
            elif entry.field == "window":
                player.start = entry.old_start
                player.end = entry.old_end
            return "OK UNDO UPDATE"
        if entry.kind == KIND_DEL:
            restored = store.add_player(entry.pid, entry.old_str, entry.old_int,
                                        entry.old_start, entry.old_end)
            if restored is None:
                return "ERR CAPACITY"
            return "OK UNDO DEL"
        if entry.kind == KIND_BOOK:
            removed = store.remove_session(entry.sid)
            if removed:
                for pid in (entry.pid, entry.other):
                    holder = store.find(pid)
                    if holder is not None and holder.games > 0:
                        holder.games -= 1
            return "OK UNDO BOOK"
        return "ERR UNKNOWN_CMD"
