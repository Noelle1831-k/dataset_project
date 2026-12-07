"""State transitions for add, update and delete with invariant checks."""

import history
import parser
import store

ERR_ARGS = "ERR ARGS"
ERR_ID = "ERR ID"
ERR_RANGE = "ERR RANGE"
ERR_LIMIT = "ERR LIMIT"
ERR_TITLE = "ERR TITLE"


def check_slot(prio, start, dur):
    if prio < 0 or prio > 5:
        return ERR_RANGE
    if start < 0 or start > store.DAY_MIN - store.SLOT_MIN:
        return ERR_RANGE
    if dur < store.SLOT_MIN or dur > 480:
        return ERR_RANGE
    if dur % store.SLOT_MIN != 0:
        return ERR_RANGE
    if start + dur > store.DAY_MIN:
        return ERR_RANGE
    return None


def numeric_triple(parts):
    prio = parser.parse_int(parts[0])
    start = parser.parse_int(parts[1])
    dur = parser.parse_int(parts[2])
    if prio is None or start is None or dur is None:
        return None
    return (prio, start, dur)


def do_add(st, hist, parts):
    if not parser.need_args(parts, 5):
        return ERR_ARGS
    tid = parser.parse_uint(parts[0])
    if tid is None or st.exists(tid):
        return ERR_ID
    triple = numeric_triple(parts[1:4])
    if triple is None:
        return ERR_ARGS
    prio, start, dur = triple
    err = check_slot(prio, start, dur)
    if err is not None:
        return err
    title = parser.join_title(parts, 4)
    if not parser.valid_title(title):
        return ERR_TITLE
    if st.count() >= store.MAX_TASKS:
        return ERR_LIMIT
    st.insert(store.Task(tid, title, prio, start, dur))
    hist.record_add(tid)
    return "OK ADD %d" % tid


def do_upd(st, hist, parts):
    if not parser.need_args(parts, 4):
        return ERR_ARGS
    tid = parser.parse_uint(parts[0])
    if tid is None:
        return ERR_ID
    task = st.get(tid)
    if task is None:
        return ERR_ID
    triple = numeric_triple(parts[1:4])
    if triple is None:
        return ERR_ARGS
    prio, start, dur = triple
    err = check_slot(prio, start, dur)
    if err is not None:
        return err
    hist.record_update(task.clone())
    task.prio = prio
    task.start = start
    task.dur = dur
    st.changes += 1
    return "OK UPD %d" % tid


def do_del(st, hist, parts):
    if not parser.need_args(parts, 1):
        return ERR_ARGS
    tid = parser.parse_uint(parts[0])
    if tid is None:
        return ERR_ID
    task = st.get(tid)
    if task is None:
        return ERR_ID
    hist.record_delete(task.clone())
    st.remove(tid)
    return "OK DEL %d" % tid


def do_undo(st, hist, parts):
    if len(parts) > 0:
        return ERR_ARGS
    if not hist.can_undo():
        return "ERR EMPTY"
    hist.undo(st)
    return "OK UNDO %d" % hist.undo_count
