"""State transitions for conditions and symptom logs."""

from parser import is_token, parse_positive, parse_int, SEV_MIN, SEV_MAX, DUR_MIN, DUR_MAX
from store import Condition


def _bad(code):
    return ("ERR", ["ERR " + code])


def add_condition(store, history, tokens):
    if len(tokens) != 5:
        return _bad("ARGS")
    name = tokens[1]
    if not is_token(name):
        return _bad("NAME")
    severity = parse_int(tokens[2], SEV_MIN, SEV_MAX)
    duration = parse_int(tokens[3], DUR_MIN, DUR_MAX)
    if severity is None or duration is None:
        return _bad("RANGE")
    symptom = tokens[4]
    if not is_token(symptom):
        return _bad("SYMPTOM")
    if store.name_taken(name):
        return _bad("DUP")
    history.record(store, "ADD")
    cid = store.allocate()
    cond = Condition(cid, name, severity, duration, symptom)
    store.insert(cond)
    return ("OK", ["OK " + str(cid)])


def log_entry(store, history, tokens):
    if len(tokens) != 5:
        return _bad("ARGS")
    cid = parse_positive(tokens[1])
    if cid is None:
        return _bad("ID")
    cond = store.get(cid)
    if cond is None:
        return _bad("ID")
    severity = parse_int(tokens[2], SEV_MIN, SEV_MAX)
    duration = parse_int(tokens[3], DUR_MIN, DUR_MAX)
    if severity is None or duration is None:
        return _bad("RANGE")
    symptom = tokens[4]
    if not is_token(symptom):
        return _bad("SYMPTOM")
    history.record(store, "LOG")
    cond.logs.append((severity, duration, symptom))
    if cond.status == "ACTIVE":
        cond.severity = severity
        cond.duration = duration
        cond.symptom = symptom
    return ("OK", ["OK " + str(cid) + " " + str(cond.log_count())])


def update_condition(store, history, tokens):
    if len(tokens) != 4:
        return _bad("ARGS")
    cid = parse_positive(tokens[1])
    if cid is None:
        return _bad("ID")
    cond = store.get(cid)
    if cond is None:
        return _bad("ID")
    severity = parse_int(tokens[2], SEV_MIN, SEV_MAX)
    duration = parse_int(tokens[3], DUR_MIN, DUR_MAX)
    if severity is None or duration is None:
        return _bad("RANGE")
    history.record(store, "UPDATE")
    cond.severity = severity
    cond.duration = duration
    if cond.severity > SEV_MAX:
        cond.severity = SEV_MAX
    return ("OK", ["OK " + str(cid)])


def resolve_condition(store, history, tokens):
    if len(tokens) != 2:
        return _bad("ARGS")
    cid = parse_positive(tokens[1])
    if cid is None:
        return _bad("ID")
    cond = store.get(cid)
    if cond is None:
        return _bad("ID")
    history.record(store, "RESOLVE")
    if cond.status != "RESOLVED":
        cond.status = "RESOLVED"
    return ("OK", ["OK " + str(cid)])


def delete_condition(store, history, tokens):
    if len(tokens) != 2:
        return _bad("ARGS")
    cid = parse_positive(tokens[1])
    if cid is None:
        return _bad("ID")
    cond = store.get(cid)
    if cond is None:
        return _bad("ID")
    history.record(store, "DEL")
    store.remove(cid)
    return ("OK", ["OK " + str(cid)])
