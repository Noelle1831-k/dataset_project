"""Create, update, delete and quiz state transitions with invariant checks."""

from parser import (
    is_ident,
    is_text,
    parse_category,
    parse_field,
    parse_int,
    parse_level,
    parse_mastery,
)
from store import make_record

QUIZ_LIMIT = 50
MASTERY_MAX = 100
MASTERY_MIN = 0


def do_add(store, journal, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not is_ident(pid):
        return ["ERR ID"]
    cat = parse_category(args[1])
    if cat is None:
        return ["ERR CAT"]
    level = parse_level(args[2])
    if level is None:
        return ["ERR LEVEL"]
    if not is_text(args[3]):
        return ["ERR TEXT"]
    if store.has(pid):
        return ["ERR DUP"]
    if store.full():
        return ["ERR FULL"]
    journal.push(pid, "ADD", None)
    store.put(pid, make_record(pid, cat, level, args[3], 0))
    return ["OK ADD " + pid]


def do_upd(store, journal, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not is_ident(pid):
        return ["ERR ID"]
    field = parse_field(args[1])
    if field is None:
        return ["ERR FIELD"]
    rec = store.get(pid)
    if rec is None:
        return ["ERR NOENT"]
    value = args[2]
    if field == "cat":
        cat = parse_category(value)
        if cat is None:
            return ["ERR CAT"]
    elif field == "level":
        level = parse_level(value)
        if level is None:
            return ["ERR LEVEL"]
    elif field == "mastery":
        mastery = parse_mastery(value)
        if mastery is None:
            return ["ERR VALUE"]
    else:
        if not is_text(value):
            return ["ERR TEXT"]
    journal.push(pid, "UPD", rec.image())
    if field == "cat":
        rec.cat = cat
    elif field == "level":
        rec.level = level
    elif field == "mastery":
        rec.mastery = mastery
    else:
        rec.text = value
    return ["OK UPD " + pid]


def do_del(store, journal, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not is_ident(pid):
        return ["ERR ID"]
    if not store.has(pid):
        return ["ERR NOENT"]
    rec = store.get(pid)
    journal.push(pid, "DEL", rec.image())
    store.drop(pid)
    return ["OK DEL " + pid]


def do_quiz(store, journal, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not is_ident(pid):
        return ["ERR ID"]
    delta = parse_int(args[1])
    if delta is None:
        return ["ERR ARG"]
    if delta < -QUIZ_LIMIT or delta > QUIZ_LIMIT:
        return ["ERR ARG"]
    rec = store.get(pid)
    if rec is None:
        return ["ERR NOENT"]
    journal.push(pid, "QUIZ", rec.image())
    store.attempts += 1
    next_value = rec.mastery + delta
    if next_value > MASTERY_MAX:
        next_value = MASTERY_MAX
    if next_value < MASTERY_MIN:
        next_value = MASTERY_MIN
    rec.mastery = next_value
    return ["OK QUIZ %s %d" % (pid, next_value)]
