"""Undo stack storing inverse records for every successful mutation."""
from store import rebuild_session

MAX_HISTORY = 256


class History:
    def __init__(self):
        self.records = []

    def push(self, record):
        if record is None:
            return
        self.records.append(record)
        while len(self.records) > MAX_HISTORY:
            del self.records[0]

    def size(self):
        return len(self.records)

    def pop(self):
        if len(self.records) == 0:
            return None
        return self.records.pop()

    def revert_log(self, store, record):
        session = store.get(record["sid"])
        if session is None:
            return None
        session.logged = session.logged - record["delta"]
        if session.logged < 0:
            session.logged = 0
        return record["sid"]

    def revert_upd(self, store, record):
        session = store.get(record["sid"])
        if session is None:
            return None
        session.minutes = record["minutes"]
        session.priority = record["priority"]
        return record["sid"]

    def revert(self, store, record):
        operation = record["op"]
        sid = record["sid"]
        if operation == "ADD":
            store.drop(sid)
            return sid
        if operation == "LOG":
            return self.revert_log(store, record)
        if operation == "UPD":
            return self.revert_upd(store, record)
        store.put(rebuild_session(record["session"]))
        return sid

    def undo(self, store):
        record = self.pop()
        if record is None:
            return "ERR NO_UNDO"
        restored = self.revert(store, record)
        if restored is None:
            return "ERR NOTFOUND"
        return "OK UNDO " + restored
