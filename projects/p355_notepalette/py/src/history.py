"""Undo stack: snapshots taken before each accepted mutation."""

from parser import arity, parse_uint

STACK_LIMIT = 240


class History:
    def __init__(self):
        self.frames = []

    def begin(self, store):
        return store.clone()

    def commit(self, snapshot, label):
        self.frames.append((snapshot, label))
        while len(self.frames) > STACK_LIMIT:
            self.frames.pop(0)

    def depth(self):
        return len(self.frames)

    def peek_label(self):
        if not self.frames:
            return None
        return self.frames[-1][1]

    def revert(self, store, want):
        taken = 0
        target = None
        while taken < want and self.frames:
            target, _label = self.frames.pop()
            taken += 1
        if target is None:
            return 0
        store.restore(target)
        return taken

    def handle(self, store, toks):
        if not arity(toks, 0, 1):
            return (False, "ERR ARGS")
        want = 1
        if len(toks) == 2:
            want = parse_uint(toks[1], 1, STACK_LIMIT)
            if want is None:
                return (False, "ERR ARGS")
        if not self.frames:
            return (False, "ERR UNDO")
        done = self.revert(store, want)
        return (True, "OK UNDO %d" % done)
