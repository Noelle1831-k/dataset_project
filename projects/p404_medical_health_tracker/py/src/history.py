"""Bounded undo stack and inverse state replay."""


def push(state, action):
    state.history.append(action)
    if len(state.history) > 8000:
        del state.history[0]


def undo(state, count):
    if count < 1:
        return "ERR ARG"
    if not state.history:
        return "ERR HISTORY"
    done = 0
    while done < count and state.history:
        action = state.history.pop()
        kind = action["kind"]
        if kind == "add":
            state.remove(action["id"])
        elif kind == "update":
            record = state.get(action["id"])
            if record is not None:
                setattr(record, action["field"], action["old"])
        elif kind == "del":
            state.put(action["record"].copy())
        done += 1
    return "OK UNDO %d" % done


def depth(state):
    return len(state.history)
