"""Create / update / delete / copy / preset transitions with validation."""

try:
    from . import parser
except ImportError:
    import parser
try:
    from . import store as store_mod
except ImportError:
    import store as store_mod
try:
    from .history import Op
except ImportError:
    from history import Op

PITCH_MIN = 0
PITCH_MAX = 127
DUR_MIN = 10
DUR_MAX = 60000
VEL_MIN = 1
VEL_MAX = 127

FIELDS = ("pitch", "dur", "vel")


def _limit(field):
    if field == "pitch":
        return (PITCH_MIN, PITCH_MAX)
    if field == "dur":
        return (DUR_MIN, DUR_MAX)
    return (VEL_MIN, VEL_MAX)


def mut_add(store, hist, sid, pitch_tok, dur_tok, vel_tok):
    if not parser.valid_id(sid):
        return "ERR SYNTAX"
    values = []
    for tok in (pitch_tok, dur_tok, vel_tok):
        val = parser.parse_int(tok)
        if val is None:
            return "ERR SYNTAX"
        values.append(val)
    pitch, dur, vel = values
    if not (PITCH_MIN <= pitch <= PITCH_MAX):
        return "ERR RANGE"
    if not (DUR_MIN <= dur <= DUR_MAX) or not (VEL_MIN <= vel <= VEL_MAX):
        return "ERR RANGE"
    if store.find(sid) >= 0:
        return "ERR DUP_ID"
    pos = store.append(store_mod.Note(sid, pitch, dur, vel))
    if pos < 0:
        return "ERR CAPACITY"
    hist.record(Op("ADD", sid=sid, pos=pos))
    return "OK ADD %s %d" % (sid, pos)


def mut_set(store, hist, sid, field_tok, value_tok):
    if not parser.valid_id(sid):
        return "ERR SYNTAX"
    field = parser.upper(field_tok)
    if field not in ("PITCH", "DUR", "VEL"):
        return "ERR FIELD"
    low_field = field.lower()
    val = parser.parse_int(value_tok)
    if val is None:
        return "ERR SYNTAX"
    lo, hi = _limit(low_field)
    if val < lo or val > hi:
        return "ERR RANGE"
    idx = store.find(sid)
    if idx < 0:
        return "ERR NO_ID"
    ev = store.events[idx]
    old = getattr(ev, low_field)
    if old == val:
        return "OK SET %s %s %d" % (sid, low_field, val)
    setattr(ev, low_field, val)
    hist.record(Op("SET", sid=sid, field=low_field, old=old, new=val))
    return "OK SET %s %s %d" % (sid, low_field, val)


def mut_del(store, hist, sid):
    if not parser.valid_id(sid):
        return "ERR SYNTAX"
    idx = store.find(sid)
    if idx < 0:
        return "ERR NO_ID"
    note = store.events[idx]
    store.remove_at(idx)
    hist.record(Op("DEL", sid=sid, pos=idx, note=note))
    return "OK DEL %s %d" % (sid, idx)


def mut_copy(store, hist, sid, new_id):
    if not parser.valid_id(sid) or not parser.valid_id(new_id):
        return "ERR SYNTAX"
    idx = store.find(sid)
    if idx < 0:
        return "ERR NO_ID"
    if store.find(new_id) >= 0:
        return "ERR DUP_ID"
    src = store.events[idx]
    clone = store_mod.Note(new_id, src.pitch, src.dur, src.vel)
    pos = store.append(clone)
    if pos < 0:
        return "ERR CAPACITY"
    hist.record(Op("COPY", sid=new_id, pos=pos))
    return "OK COPY %s %s %d" % (sid, new_id, pos)


def mut_load(store, hist, style_tok):
    name = parser.upper(style_tok)
    idx = store_mod.style_index(name)
    if idx < 0:
        return "ERR NO_STYLE"
    hist.record(Op("STYLE", style_idx=store.style_idx))
    store.style_idx = idx
    return "OK STYLE %s %d" % (name, store_mod.STYLES[idx][1])
