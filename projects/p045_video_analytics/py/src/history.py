import store


def record_mutation(st, kind, vid, existed, snapshot):
    if existed and snapshot is not None:
        preserved = store.clone_video(snapshot)
    else:
        preserved = None
    st.record(kind, vid, existed, preserved)
    return len(st.history)


def history_size(st):
    return len(st.history)


def peek_action(st):
    if len(st.history) == 0:
        return None
    entry = st.history[len(st.history) - 1]
    return entry[0]


def apply_undo(st, n):
    applied = 0
    while applied < n:
        entry = st.pop_history()
        if entry is None:
            break
        kind, vid, existed, snapshot = entry
        if existed and snapshot is not None:
            st.insert(store.clone_video(snapshot))
        else:
            st.remove(vid)
        applied = applied + 1
    return applied


def count_actions(st, kind):
    total = 0
    for entry in st.history:
        if entry[0] == kind:
            total = total + 1
    return total
