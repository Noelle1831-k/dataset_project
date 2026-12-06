from store import store_get, store_remove, store_restore


class History:
    def __init__(self):
        self.frames = []

    def push(self, frame):
        if frame is None:
            return
        self.frames.append(frame)
        if len(self.frames) > 4096:
            self.frames.pop(0)

    def depth(self):
        return len(self.frames)

    def is_empty(self):
        return len(self.frames) == 0

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()


def apply_inverse(store, frame):
    if frame is None:
        return "ERR EMPTY"
    kind = frame["kind"]
    aid = frame["id"]
    before = frame["before"]
    if kind == "ADD":
        store_remove(store, aid)
        return "OK ADD-" + aid
    if kind == "DEL":
        store_restore(store, before)
        return "OK DEL-" + aid
    if kind == "UPD":
        current = store_get(store, aid)
        if current is None:
            store_restore(store, before)
        else:
            current["score"] = before["score"]
            current["sent"] = before["sent"]
        return "OK UPD-" + aid
    if kind == "VIEW":
        current = store_get(store, aid)
        if current is None:
            store_restore(store, before)
        else:
            current["views"] = before["views"]
        return "OK VIEW-" + aid
    return "ERR ARGS"


def undo(store, hist):
    if hist.is_empty():
        return "ERR EMPTY"
    frame = hist.pop()
    apply_inverse(store, frame)
    return "OK UNDO " + str(hist.depth())
