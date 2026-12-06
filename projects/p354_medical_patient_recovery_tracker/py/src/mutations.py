"""Create / update / delete transitions plus the undo entries they emit."""

from store import make_patient, score_of, LOW_AGE, HIGH_AGE, LOW_BP, HIGH_BP
from parser import to_int, in_range, valid_plan, valid_kind


def snapshot(record):
    """Copy a record into a plain dict the history stack can hold."""
    if record is None:
        return None
    copy = {}
    for key in record:
        copy[key] = record[key]
    return copy


def cmd_add(store, args):
    """ADD <id> <name> <age> <plan> <adh> <phy> <fol>."""
    if len(args) != 7:
        return ("ERR ARGS", None)
    pid = args[0]
    name = args[1]
    age = to_int(args[2])
    plan = args[3]
    adh = to_int(args[4])
    phy = to_int(args[5])
    fol = to_int(args[6])
    if age is None or adh is None or phy is None or fol is None:
        return ("ERR ARGS", None)
    if not valid_plan(plan):
        return ("ERR PLAN", None)
    if not in_range(age, LOW_AGE, HIGH_AGE):
        return ("ERR RANGE", None)
    for value in (adh, phy, fol):
        if not in_range(value, LOW_BP, HIGH_BP):
            return ("ERR RANGE", None)
    if store.has(pid):
        return ("ERR DUP", None)
    record = make_patient(pid, name, age, plan, adh, phy, fol)
    store.insert(record)
    entry = {"kind": "add", "id": pid, "record": None}
    return ("OK", entry)


def cmd_milestone(store, args):
    """MILESTONE <id> <kind> <value> rewrites one basis-point field."""
    if len(args) != 3:
        return ("ERR ARGS", None)
    pid = args[0]
    kind = args[1]
    value = to_int(args[2])
    if value is None:
        return ("ERR ARGS", None)
    if not valid_kind(kind):
        return ("ERR KIND", None)
    if not in_range(value, LOW_BP, HIGH_BP):
        return ("ERR RANGE", None)
    record = store.get(pid)
    if record is None:
        return ("ERR NOENT", None)
    entry = {"kind": "set", "id": pid, "record": snapshot(record)}
    record[kind] = value
    return ("OK", entry)


def cmd_update(store, args):
    """UPDATE <id> <field> <value> for name / age / plan."""
    if len(args) != 3:
        return ("ERR ARGS", None)
    pid = args[0]
    field = args[1]
    raw = args[2]
    record = store.get(pid)
    if field == "name":
        entry = {"kind": "set", "id": pid, "record": snapshot(record)}
        if record is None:
            return ("ERR NOENT", None)
        record["name"] = raw
        return ("OK", entry)
    if field == "age":
        value = to_int(raw)
        if value is None:
            return ("ERR ARGS", None)
        if not in_range(value, LOW_AGE, HIGH_AGE):
            return ("ERR RANGE", None)
        if record is None:
            return ("ERR NOENT", None)
        entry = {"kind": "set", "id": pid, "record": snapshot(record)}
        record["age"] = value
        return ("OK", entry)
    if field == "plan":
        if not valid_plan(raw):
            return ("ERR PLAN", None)
        if record is None:
            return ("ERR NOENT", None)
        entry = {"kind": "set", "id": pid, "record": snapshot(record)}
        record["plan"] = raw
        return ("OK", entry)
    return ("ERR FIELD", None)


def cmd_delete(store, args):
    """DEL <id> removes a record and stores a full copy for undo."""
    if len(args) != 1:
        return ("ERR ARGS", None)
    pid = args[0]
    record = store.get(pid)
    if record is None:
        return ("ERR NOENT", None)
    entry = {"kind": "del", "id": pid, "record": snapshot(record)}
    store.remove(pid)
    return ("OK", entry)


def describe(record):
    """Compact one-line rendering used by the UPDATE echo path."""
    parts = []
    parts.append(record["id"])
    parts.append(record["name"])
    parts.append(str(record["age"]))
    parts.append(record["plan"])
    parts.append(str(score_of(record)))
    return " ".join(parts)
