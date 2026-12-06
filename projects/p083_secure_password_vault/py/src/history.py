"""LIFO undo log holding the inverse information of each mutation."""

HISTORY_LIMIT = 800


class Action:
    __slots__ = ("kind", "eid", "snap")

    def __init__(self, kind, eid, snap=None):
        self.kind = kind
        self.eid = eid
        self.snap = snap


class History:
    def __init__(self):
        self.actions = []

    def push(self, kind, eid, snap=None):
        self.actions.append(Action(kind, eid, snap))
        if len(self.actions) > HISTORY_LIMIT:
            self.actions.pop(0)

    def pop(self):
        if not self.actions:
            return None
        return self.actions.pop()

    def depth(self):
        return len(self.actions)


def undo(st, hist):
    action = hist.pop()
    if action is None:
        return ["ERR NOHIST"]
    if action.kind == "ADD":
        st.drop_entry(action.eid)
    elif action.kind == "DEL":
        if action.snap is not None:
            st.restore_entry(action.snap)
    else:
        entry = st.find_entry(action.eid)
        if entry is None:
            return ["ERR NOID"]
        _, _, _, password, score, grade = action.snap
        entry.password = password
        entry.score = score
        entry.grade = grade
    return ["OK UNDO %s %d" % (action.kind, action.eid)]
