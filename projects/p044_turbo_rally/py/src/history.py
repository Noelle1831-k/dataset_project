"""Bounded snapshot stack that powers the UNDO command."""

HISTORY_LIMIT = 32


class History:
    """Keeps whole-session snapshots for deterministic rollback."""

    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.stack = []

    def size(self):
        return len(self.stack)

    def push(self, store):
        self.stack.append(store.snapshot())
        while len(self.stack) > self.limit:
            self.stack.pop(0)

    def drop(self):
        if self.stack:
            self.stack.pop()

    def rollback(self, store, steps):
        """Restore up to `steps` snapshots and report how many were used."""
        used = 0
        while used < steps and self.stack:
            snap = self.stack.pop()
            store.restore(snap)
            used += 1
        return used


def do_undo(store, history, tokens):
    from mutations import ERR_ARGS, ERR_NUM, ERR_RANGE, ERR_EMPTY
    from parser import parse_int, parse_count, in_range
    if not parse_count(tokens, 1, 2):
        return ([ERR_ARGS], False)
    steps = 1
    if len(tokens) == 2:
        value, ok = parse_int(tokens[1])
        if not ok:
            return ([ERR_NUM], False)
        steps = value
    if not in_range(steps, 1, 32):
        return ([ERR_RANGE], False)
    if history.size() == 0:
        return ([ERR_EMPTY], False)
    used = history.rollback(store, steps)
    return (["OK UNDO %d" % used], True)
