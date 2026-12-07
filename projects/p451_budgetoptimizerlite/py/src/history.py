"""Undo stack replay: each accepted mutation stores its inverse operation."""

import parser


def _undo_record(st, rec):
    op = rec.get("op")
    if op == "add":
        st.remove(rec["eid"])
        return True
    if op == "del":
        st.insert(rec["entry"].clone())
        return True
    if op == "set":
        target = st.find(rec["eid"])
        if target is None:
            return False
        setattr(target, rec["field"], rec["old"])
        st.seq += 1
        return True
    return False


def undo(st, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    steps, code = parser.parse_count(tokens[1], parser.MAX_STEPS)
    if code is not None:
        return "ERR " + code
    applied = 0
    while applied < steps:
        rec = st.pop_history()
        if rec is None:
            break
        _undo_record(st, rec)
        applied += 1
    return "OK UNDO %d %d" % (applied, st.count())


def pending(st):
    return len(st.history)


def peek_ops(st, limit):
    """Diagnostic helper: list the newest op kinds, newest first."""
    kinds = []
    for rec in reversed(st.history):
        if len(kinds) >= limit:
            break
        kinds.append(rec.get("op", "?"))
    return kinds
