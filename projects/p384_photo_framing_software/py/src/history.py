"""Undo stack: record, pop and invert each state transition."""
import store as S


def record(store, kind, fid, before, extra):
    store.history.append((kind, fid, before, extra))


def depth(store):
    return len(store.history)


def cmd_undo(st):
    if len(st.history) == 0:
        return ("ERR NO_UNDO", False)
    kind, fid, before, extra = st.history.pop()
    if kind == "frame":
        idx = st.index_of(fid)
        if idx >= 0:
            st.remove_at(idx)
    elif kind == "delete":
        frame, idx = extra
        at = idx
        if at > len(st.frames):
            at = len(st.frames)
        if at < 0:
            at = 0
        st.frames.insert(at, frame)
    else:
        frame = st.find(fid)
        if frame is not None and before is not None:
            frame.restore(before)
    return ("OK UNDO %s %d" % (kind, fid), True)


def peek_kind(st):
    if len(st.history) == 0:
        return "-"
    return st.history[-1][0]
