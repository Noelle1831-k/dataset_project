"""LIFO undo journal storing each mutating action together with its inverse."""


def record_place(st, pid, r, c, tile, gain):
    """Journal a placement so UNDO can clear the cell and refund the gain."""
    st.history.append(("P", pid, r, c, tile, gain))


def record_remove(st, pid, r, c, tile, delta):
    """Journal a removal including the negative delta it applied."""
    st.history.append(("R", pid, r, c, tile, delta))


def depth(st):
    """Number of actions currently available for rollback."""
    return len(st.history)


def undo_last(st):
    """Replay the inverse of the newest journalled action."""
    if not st.history:
        return "ERR NO_UNDO"
    entry = st.history.pop()
    kind, pid, r, c, tile, delta = entry
    if kind == "P":
        st.clear_cell(r, c)
        st.counts[pid] -= 1
        st.bump(pid, -delta)
        st.played -= 1
    else:
        st.set_cell(r, c, tile, pid)
        st.counts[pid] += 1
        st.bump(pid, -delta)
    st.undone += 1
    return "OK %d" % st.undone


def cmd_undo(st, args):
    """UNDO takes no arguments and reports the cumulative undo counter."""
    if len(args) != 0:
        return "ERR BAD_ARGS"
    if st.n_players == 0:
        return "ERR NO_INIT"
    return undo_last(st)
