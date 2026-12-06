"""State transitions: add, update and delete with invariant checks."""

import history
import parser
import store

ID_MIN = 1
ID_MAX = 1000000
DAY_MIN = 0
DAY_MAX = 999
SEV_MIN = 1
SEV_MAX = 10
DUR_MIN = 1
DUR_MAX = 1440


def field_errors(toks, sev_index):
    """Validate (severity, duration) token pairs in a fixed order."""
    severity = parser.parse_range(toks[sev_index], SEV_MIN, SEV_MAX)
    if severity is None:
        return None, None, "ERR BAD_SEVERITY"
    duration = parser.parse_range(toks[sev_index + 1], DUR_MIN, DUR_MAX)
    if duration is None:
        return None, None, "ERR BAD_DURATION"
    return severity, duration, None


def find_id(toks, index):
    """Validate a primary key token, returning (value, error)."""
    value = parser.parse_range(toks[index], ID_MIN, ID_MAX)
    if value is None:
        return None, "ERR BAD_ID"
    return value, None


def handle_add(ctx, toks):
    """ADD <id> <day> <symptom> <severity> <duration>."""
    ident, err = find_id(toks, 1)
    if err is not None:
        return [err]
    day = parser.parse_range(toks[2], DAY_MIN, DAY_MAX)
    if day is None:
        return ["ERR BAD_DAY"]
    if not parser.is_symptom(toks[3]):
        return ["ERR BAD_SYMPTOM"]
    severity, duration, err = field_errors(toks, 4)
    if err is not None:
        return [err]
    if store.by_id(ctx["store"], ident) is not None:
        return ["ERR DUP_ID"]
    item = store.record(ident, day, toks[3], severity, duration)
    if not store.append_record(ctx["store"], item):
        return ["ERR CAPACITY"]
    history.record(ctx["history"], ident, None)
    return ["OK " + str(ident)]


def handle_update(ctx, toks):
    """UPDATE <id> <severity> <duration>."""
    ident, err = find_id(toks, 1)
    if err is not None:
        return [err]
    severity, duration, err = field_errors(toks, 2)
    if err is not None:
        return [err]
    item = store.by_id(ctx["store"], ident)
    if item is None:
        return ["ERR NOT_FOUND"]
    history.record(ctx["history"], ident, dict(item))
    item["severity"] = severity
    item["duration"] = duration
    return ["OK " + str(ident)]


def handle_del(ctx, toks):
    """DEL <id>."""
    ident, err = find_id(toks, 1)
    if err is not None:
        return [err]
    index = store.find_index(ctx["store"], ident)
    if index < 0:
        return ["ERR NOT_FOUND"]
    item = ctx["store"]["records"][index]
    history.record(ctx["history"], ident, dict(item))
    store.remove_at(ctx["store"], index)
    return ["OK " + str(ident)]
