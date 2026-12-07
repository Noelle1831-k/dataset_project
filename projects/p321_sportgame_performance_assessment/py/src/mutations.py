"""State transitions for the roster and performance records."""

import history
import parser
import store as store_mod
from parser import MAX_WORD

LIMITS = ((0, 99), (0, 99), (0, 999), (0, 99))


def read_metrics(parts):
    """Validate four metric tokens, returning (error, values)."""
    numbers = []
    for idx in range(4):
        value = parser.parse_int(parts[idx])
        if value is None:
            return ("ERR BAD_ARG", None)
        low, high = LIMITS[idx]
        if value < low or value > high:
            return ("ERR RANGE", None)
        numbers.append(value)
    goals = numbers[0]
    shots = numbers[3]
    if goals > shots:
        return ("ERR RANGE", None)
    return ("", (goals, numbers[1], numbers[2], shots))


def add_athlete(store, toks):
    if len(toks) != 3:
        return "ERR ARG_COUNT"
    ath_id = toks[1]
    name = toks[2]
    if not parser.is_word(ath_id, MAX_WORD) or not parser.is_word(name, MAX_WORD):
        return "ERR BAD_ARG"
    if store.find_athlete(ath_id) is not None:
        return "ERR DUP_ID"
    if store.roster_size() >= store.capacity:
        return "ERR CAPACITY"
    store.athletes[ath_id] = store_mod.Athlete(ath_id, name, store.sport)
    history.push(store, {"kind": "ADD", "ath_id": ath_id})
    return "OK ADD " + ath_id + " " + name + " " + store.sport


def add_record(store, toks):
    if len(toks) != 7:
        return "ERR ARG_COUNT"
    rid = parser.parse_id(toks[1])
    if rid is None:
        return "ERR BAD_ARG"
    ath_id = toks[2]
    if not parser.is_word(ath_id, MAX_WORD):
        return "ERR BAD_ARG"
    code, values = read_metrics(toks[3:7])
    if values is None:
        return code
    if store.find_record(rid) is not None:
        return "ERR DUP_RID"
    if store.find_athlete(ath_id) is None:
        return "ERR NO_ATHLETE"
    if store.record_size() >= store.capacity:
        return "ERR CAPACITY"
    rec = store_mod.Record(rid, ath_id, values[0], values[1], values[2], values[3])
    store.attach_record(rec)
    history.push(store, {"kind": "RECORD", "rid": rid})
    return "OK RECORD " + str(rid)


def edit_record(store, toks):
    if len(toks) != 6:
        return "ERR ARG_COUNT"
    rid = parser.parse_id(toks[1])
    if rid is None:
        return "ERR BAD_ARG"
    code, values = read_metrics(toks[2:6])
    if values is None:
        return code
    rec = store.find_record(rid)
    if rec is None:
        return "ERR NO_RECORD"
    prev = rec.metrics()
    rec.assign(values[0], values[1], values[2], values[3])
    history.push(store, {"kind": "EDIT", "rid": rid, "prev": prev})
    return "OK EDIT " + str(rid)


def delete_record(store, toks):
    if len(toks) != 2:
        return "ERR ARG_COUNT"
    rid = parser.parse_id(toks[1])
    if rid is None:
        return "ERR BAD_ARG"
    rec = store.find_record(rid)
    if rec is None:
        return "ERR NO_RECORD"
    snapshot = store_mod.Record(rid, rec.ath_id, rec.goals, rec.assists, rec.minutes, rec.shots)
    store.detach_record(rid)
    history.push(store, {"kind": "DEL", "rid": rid, "snap": snapshot})
    return "OK DEL " + str(rid)


def init_session(store, toks):
    if len(toks) != 3:
        return "ERR ARG_COUNT"
    sport = toks[1]
    capacity = parser.parse_int(toks[2])
    if not parser.is_word(sport, parser.MAX_SPORT):
        return "ERR BAD_ARG"
    if capacity is None or capacity < 1 or capacity > 50000:
        return "ERR RANGE"
    store.reset(sport, capacity)
    return "OK INIT " + sport + " " + str(capacity)
