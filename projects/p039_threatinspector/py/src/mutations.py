"""Create, update, delete and quarantine state transitions."""

import parser
import ranking
import store as store_mod


def cmd_add(tokens, st, hist):
    if not parser.validate_arity(tokens, 7):
        return parser.error_line("ARG_COUNT")
    fid = parser.parse_id(tokens[1])
    if fid is None:
        return parser.error_line("BAD_ID")
    if st.has(fid):
        return parser.error_line("DUP_ID")
    if st.at_capacity():
        return parser.error_line("CAPACITY")
    name = parser.parse_name(tokens[2])
    if name is None:
        return parser.error_line("BAD_NAME")
    score = parser.parse_int(tokens[3], 0, 100)
    if score is None:
        return parser.error_line("BAD_INT")
    size = parser.parse_int(tokens[4], 0, 1000000)
    if size is None:
        return parser.error_line("BAD_INT")
    cls = parser.parse_class(tokens[5])
    if cls is None:
        return parser.error_line("BAD_CLASS")
    flags = parser.parse_flags(tokens[6])
    if flags is None:
        return parser.error_line("BAD_INT")
    rec = store_mod.Record(fid, name, score, size, cls, flags)
    st.insert(rec)
    hist.push({"kind": "ADD", "id": fid, "snapshot": rec.snapshot()})
    return ["OK ADD " + fid + " " + str(ranking.threat_of(rec))]


def cmd_update(tokens, st, hist):
    if not parser.validate_arity(tokens, 5):
        return parser.error_line("ARG_COUNT")
    fid = parser.parse_id(tokens[1])
    if fid is None:
        return parser.error_line("BAD_ID")
    rec = st.get(fid)
    if rec is None:
        return parser.error_line("NOT_FOUND")
    score = parser.parse_int(tokens[2], 0, 100)
    if score is None:
        return parser.error_line("BAD_INT")
    cls = parser.parse_class(tokens[3])
    if cls is None:
        return parser.error_line("BAD_CLASS")
    flags = parser.parse_flags(tokens[4])
    if flags is None:
        return parser.error_line("BAD_INT")
    hist.push({"kind": "UPDATE", "id": fid, "snapshot": rec.snapshot()})
    rec.score = score
    rec.cls = cls
    rec.flags = flags
    return ["OK UPDATE " + fid + " " + str(ranking.threat_of(rec))]


def cmd_remove(tokens, st, hist):
    if not parser.validate_arity(tokens, 2):
        return parser.error_line("ARG_COUNT")
    fid = parser.parse_id(tokens[1])
    if fid is None:
        return parser.error_line("BAD_ID")
    rec = st.get(fid)
    if rec is None:
        return parser.error_line("NOT_FOUND")
    hist.push({"kind": "REMOVE", "id": fid, "snapshot": rec.snapshot()})
    st.erase(fid)
    return ["OK REMOVE " + fid]


def cmd_quarantine(tokens, st, hist):
    if not parser.validate_arity(tokens, 2):
        return parser.error_line("ARG_COUNT")
    fid = parser.parse_id(tokens[1])
    if fid is None:
        return parser.error_line("BAD_ID")
    rec = st.get(fid)
    if rec is None:
        return parser.error_line("NOT_FOUND")
    if rec.quarantined:
        return parser.error_line("ALREADY_QUAR")
    threat = ranking.threat_of(rec)
    if threat < 65:
        return parser.error_line("LOW_THREAT")
    hist.push({"kind": "QUARANTINE", "id": fid, "snapshot": rec.snapshot()})
    rec.quarantined = True
    return ["OK QUARANTINE " + fid + " " + str(threat)]
