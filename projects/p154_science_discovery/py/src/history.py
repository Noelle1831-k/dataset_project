"""Undo stack with inverse application of recorded state transitions."""

from store import MAX_HISTORY
from parser import parse_positive


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        self.entries.append(entry)
        if len(self.entries) > MAX_HISTORY:
            self.entries = self.entries[-MAX_HISTORY:]

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def undo(self, store, n):
        done = 0
        while done < n:
            if len(self.entries) == 0:
                break
            entry = self.pop()
            kind = entry["kind"]
            if kind == "EXP":
                store.remove_exp(entry["eid"])
            elif kind == "TRIAL":
                store.remove_trial(entry["tid"])
            elif kind == "STATE":
                exp = store.exp_by_id.get(entry["eid"])
                if exp is not None:
                    exp.state = entry["prev"]
            done += 1
        return done


def do_undo(store, hist, parts):
    if len(parts) != 2:
        return ["ERR BAD_ARG"]
    n = parse_positive(parts[1])
    if n is None:
        return ["ERR BAD_ARG"]
    done = hist.undo(store, n)
    return ["OK UNDO %d" % done]
