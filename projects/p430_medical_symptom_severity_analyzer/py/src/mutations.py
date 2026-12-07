"""Create, update, and delete transitions with domain invariants."""

from parser import valid_day, valid_severity, valid_duration, is_sym


def create_record(store, sym, day, severity, duration):
    if not is_sym(sym):
        return None, "SYM"
    if not valid_day(day):
        return None, "ARG"
    if not valid_severity(severity) or not valid_duration(duration):
        return None, "ARG"
    if store.find_pair(sym, day) is not None:
        return None, "DUP"
    rec = store.add(sym, day, severity, duration)
    return {"kind": "LOG", "rec": rec}, None


def update_record(store, record_id, severity, duration):
    if record_id is None or record_id <= 0:
        return None, "ARG"
    if not valid_severity(severity) or not valid_duration(duration):
        return None, "ARG"
    old = store.find_id(record_id)
    if old is None:
        return None, "NOTFOUND"
    snapshot = dict(old)
    old["severity"] = severity
    old["duration"] = duration
    return {"kind": "UPDATE", "rec": snapshot}, None


def delete_record(store, record_id):
    if record_id is None or record_id <= 0:
        return None, "ARG"
    old = store.find_id(record_id)
    if old is None:
        return None, "NOTFOUND"
    snapshot = dict(old)
    store.remove_id(record_id)
    return {"kind": "DELETE", "rec": snapshot}, None
