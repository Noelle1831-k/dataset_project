"""Bounded undo journal that replays inverse mutation entries."""

LIMIT = 250


class History:
    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        if len(self.entries) >= LIMIT:
            del self.entries[0]
        self.entries.append(entry)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []


def record_update(st, fid, snapshot):
    rec = st.get(fid)
    if rec is None:
        return
    rec.score = snapshot[2]
    rec.size = snapshot[3]
    rec.cls = snapshot[4]
    rec.flags = snapshot[5]
    rec.quarantined = snapshot[6]


def apply_undo(st, hist):
    entry = hist.pop()
    if entry is None:
        return ["ERR EMPTY_HISTORY"]
    kind = entry["kind"]
    fid = entry["id"]
    if kind == "ADD":
        st.erase(fid)
    elif kind == "REMOVE":
        st.rebuild(entry["snapshot"])
    else:
        record_update(st, fid, entry["snapshot"])
    return ["OK UNDO " + kind + " " + fid]
