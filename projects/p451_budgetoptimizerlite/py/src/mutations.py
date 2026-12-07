"""State transitions: create, update, delete with validation + history records."""

import parser
import store


def _entry_line(e):
    return "ENTRY %s %s %d %s %d %d %d" % (
        e.eid, e.kind, e.amount, e.cat, e.goal, e.prio, e.balance())


def add_entry(st, tokens):
    if len(tokens) < 5 or len(tokens) > 7:
        return "ERR SYNTAX"
    eid, code = parser.parse_id(tokens[1])
    if code is not None:
        return "ERR " + code
    kind, code = parser.parse_kind(tokens[2])
    if code is not None:
        return "ERR " + code
    amount, code = parser.parse_amount(tokens[3])
    if code is not None:
        return "ERR " + code
    cat, code = parser.parse_cat(tokens[4])
    if code is not None:
        return "ERR " + code
    goal = 0
    prio = 50
    if len(tokens) >= 6:
        goal, code = parser.parse_amount(tokens[5])
        if code is not None:
            return "ERR " + code
    if len(tokens) == 7:
        prio, code = parser.parse_prio(tokens[6])
        if code is not None:
            return "ERR " + code
    if st.has(eid):
        return "ERR DUP"
    entry = store.Entry(eid, kind, amount, cat, goal, prio)
    st.insert(entry)
    st.push_history({"op": "add", "eid": eid})
    return "OK ADD %s %d" % (eid, st.count())


def _set_value(field, raw):
    if field == "kind":
        return parser.parse_kind(raw)
    if field == "amount":
        return parser.parse_amount(raw)
    if field == "goal":
        return parser.parse_amount(raw)
    if field == "prio":
        return parser.parse_prio(raw)
    if field == "cat":
        return parser.parse_cat(raw)
    return None, "FIELD"


def set_field(st, tokens):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    eid, code = parser.parse_id(tokens[1])
    if code is not None:
        return "ERR " + code
    if not st.has(eid):
        return "ERR MISSING"
    field = tokens[2].lower()
    value, code = _set_value(field, tokens[3])
    if code is not None:
        return "ERR " + code
    entry = st.find(eid)
    old = getattr(entry, field)
    if old == value:
        st.push_history({"op": "set", "eid": eid, "field": field, "old": old})
        return "OK SET %s %d" % (eid, st.count())
    setattr(entry, field, value)
    st.seq += 1
    st.push_history({"op": "set", "eid": eid, "field": field, "old": old})
    return "OK SET %s %d" % (eid, st.count())


def del_entry(st, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    eid, code = parser.parse_id(tokens[1])
    if code is not None:
        return "ERR " + code
    if not st.has(eid):
        return "ERR MISSING"
    old = st.remove(eid)
    st.push_history({"op": "del", "entry": old.clone()})
    return "OK DEL %s %d" % (eid, st.count())
