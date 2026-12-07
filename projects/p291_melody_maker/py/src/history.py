"""Undo stack: records forward edits and replays their exact inverses."""

try:
    from . import store as store_mod
except ImportError:
    import store as store_mod

MAX_HIST = 512


class Op:
    """One recorded edit plus everything needed to invert it."""

    def __init__(self, kind, sid="", field="", old=0, new=0, pos=-1, note=None, style_idx=0):
        self.kind = kind
        self.sid = sid
        self.field = field
        self.old = old
        self.new = new
        self.pos = pos
        self.note = note
        self.style_idx = style_idx


class History:
    def __init__(self):
        self.ops = []

    def record(self, op):
        if len(self.ops) >= MAX_HIST:
            self.ops.pop(0)
        self.ops.append(op)

    def depth(self):
        return len(self.ops)

    def undo(self, store):
        if not self.ops:
            return "ERR NO_UNDO"
        op = self.ops.pop()
        return apply_inverse(store, op)


def apply_inverse(store, op):
    """Roll the store back to the state preceding `op`."""
    if op.kind == "ADD" or op.kind == "COPY":
        idx = store.find(op.sid)
        if idx >= 0:
            store.remove_at(idx)
        return "OK UNDO " + op.kind + " " + op.sid
    if op.kind == "SET":
        ev = store.get(op.sid)
        if ev is not None:
            if op.field == "pitch":
                ev.pitch = op.old
            elif op.field == "dur":
                ev.dur = op.old
            elif op.field == "vel":
                ev.vel = op.old
        return "OK UNDO SET " + op.sid
    if op.kind == "DEL":
        if op.note is not None:
            restored = op.note.clone()
            store.insert_at(op.pos, restored)
        return "OK UNDO DEL " + op.sid
    if op.kind == "STYLE":
        if 0 <= op.style_idx < len(store_mod.STYLES):
            store.style_idx = op.style_idx
        return "OK UNDO STYLE " + store_mod.STYLES[store.style_idx][0]
    return "ERR NO_UNDO"
