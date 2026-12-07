"""Bounded undo stack plus the UNDO command handler."""

import parser as lex
import store as arena


class History:
    def __init__(self, limit):
        self.limit = limit
        self.stack = []

    def push(self, snap):
        if len(self.stack) >= self.limit:
            self.stack.pop(0)
        self.stack.append(snap)

    def depth(self):
        return len(self.stack)

    def top(self):
        if len(self.stack) == 0:
            return None
        return self.stack[-1]

    def pop(self):
        if len(self.stack) == 0:
            return None
        return self.stack.pop()


def do_undo(st, hist, toks):
    if len(toks) != 1:
        return [lex.err("ARGS")]
    snap = hist.pop()
    if snap is None:
        return [lex.err("NO_UNDO")]
    st.restore(snap)
    return ["OK UNDO " + str(st.tick)]
