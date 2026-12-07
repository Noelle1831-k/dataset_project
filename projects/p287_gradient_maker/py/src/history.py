"""Bounded snapshot stack: every accepted mutation records the prior state."""

import parser

HISTORY_LIMIT = 128


class History:
    __slots__ = ("states",)

    def __init__(self):
        self.states = []

    def push(self, snap):
        if len(self.states) >= HISTORY_LIMIT:
            self.states.pop(0)
        self.states.append(snap)

    def undo(self, store, k):
        done = 0
        while done < k and len(self.states) > 0:
            store.restore(self.states.pop())
            done += 1
        return done


def handle_undo(store, hist, args):
    if len(args) > 1:
        return ["ERR ARG"]
    k = 1
    if len(args) == 1:
        k = parser.as_int(args[0])
        if not parser.in_range(k, 1, HISTORY_LIMIT):
            return ["ERR RANGE"]
    rolled = hist.undo(store, k)
    return ["OK UNDO %d" % rolled]
