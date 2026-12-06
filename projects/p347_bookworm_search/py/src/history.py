"""Bounded undo stack with full inverse snapshots."""

import parser
import store

HISTORY_LIMIT = 500


def _rebuild(snap):
    return store.make_book(
        snap["id"], snap["title"], snap["author"], snap["year"],
        snap["pages"], snap["rating"], snap["tags"]
    )


class History:
    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.entries = []

    def size(self):
        return len(self.entries)

    def empty(self):
        return len(self.entries) == 0

    def record_add(self, book):
        self.push({"op": "ADD", "id": book.id, "old": None, "new": book.snapshot()})

    def record_update(self, book_id, old_snap):
        self.push({"op": "UPDATE", "id": book_id, "old": old_snap, "new": None})

    def record_delete(self, book):
        self.push({"op": "DEL", "id": book.id, "old": book.snapshot(), "new": None})

    def push(self, entry):
        self.entries.append(entry)
        while len(self.entries) > self.limit:
            self.entries.pop(0)

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []

    def kinds(self):
        result = []
        for entry in self.entries:
            result.append(entry["op"])
        return result


def perform_undo(lib, hist):
    entry = hist.pop()
    if entry is None:
        return False, parser.ERR_EMPTY_HISTORY
    op = entry["op"]
    book_id = entry["id"]
    if op == "ADD":
        lib.drop(book_id)
    elif op == "UPDATE":
        book = lib.get(book_id)
        if book is None:
            if not lib.insert(_rebuild(entry["old"])):
                return False, parser.ERR_LIMIT
        else:
            book.restore(entry["old"])
    elif op == "DEL":
        if lib.has(book_id):
            lib.drop(book_id)
        if lib.full():
            return False, parser.ERR_LIMIT
        lib.reinsert(_rebuild(entry["old"]))
    return True, "OK UNDO " + op + "|" + book_id
