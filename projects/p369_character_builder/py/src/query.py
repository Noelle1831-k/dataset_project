"""Read-only lookups: single character rendering and filtered listings."""

from parser import is_word, parse_filter
from analytics import char_score, char_power


def cmd_get(store, args, out):
    """Emit the full canonical CHAR row for one character."""
    if len(args) != 1:
        out.append("ERR ARGS")
        return False
    cid = args[0]
    if not is_word(cid, 16):
        out.append("ERR ARGS")
        return False
    ch = store.lookup(cid)
    if ch is None:
        out.append("ERR NOTFOUND")
        return False
    score = char_score(ch)
    power = char_power(ch)
    row = "CHAR " + ch.cid + " " + ch.name + " " + ch.race + " " + ch.klass
    row = row + " " + str(ch.level) + " " + str(ch.str) + " " + str(ch.dex)
    row = row + " " + str(ch.int) + " " + str(ch.vit) + " " + str(score)
    row = row + " " + str(power) + " " + str(ch.equip_count())
    row = row + " " + str(store.points)
    out.append(row)
    return True


def match(ch, race, klass):
    """Predicate combining both optional filters with short-circuit logic."""
    if race != "" and ch.race != race:
        return False
    if klass != "" and ch.klass != klass:
        return False
    return True


def cmd_list(store, args, out):
    """List characters in insertion order under optional race/class filters."""
    filters = parse_filter(args)
    if filters is None:
        out.append("ERR ARGS")
        return False
    race, klass = filters
    rows = []
    for ch in store.scan():
        if not match(ch, race, klass):
            continue
        score = char_score(ch)
        power = char_power(ch)
        rows.append("ROW " + ch.cid + " " + str(score) + " " + str(power)
                    + " " + str(ch.level))
    out.append("LIST " + str(len(rows)))
    for row in rows:
        out.append(row)
    return True


def find_by_name(store, name):
    """Linear scan helper used by queries that address characters by name."""
    hits = []
    for ch in store.scan():
        if ch.name == name:
            hits.append(ch)
    return hits
