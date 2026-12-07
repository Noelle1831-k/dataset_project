"""Create/update state transitions with validation and invariant checks."""

import parser
import store
import ranking


def create_athlete(state, hist, tokens):
    if not parser.arity(tokens, 6):
        return "ERR ARG"
    aid, name, sport, age_tok, level_tok = tokens[1:]
    if not (parser.is_name(aid) and parser.is_name(name) and parser.is_name(sport)):
        return "ERR ARG"
    age = parser.parse_int(age_tok, 10, 90)
    level = parser.parse_int(level_tok, 1, 5)
    if age is None or level is None:
        return "ERR ARG"
    if state.get_athlete(aid) is not None:
        return "ERR DUP"
    athlete = store.Athlete(aid, name, sport, age, level)
    state.add_athlete(athlete)
    hist.push({"kind": "ATHLETE", "aid": aid})
    return "OK ATHLETE " + aid


def create_exercise(state, hist, tokens):
    if not parser.arity(tokens, 6):
        return "ERR ARG"
    eid, name, sport, secs_tok, load_tok = tokens[1:]
    if not (parser.is_name(eid) and parser.is_name(name) and parser.is_name(sport)):
        return "ERR ARG"
    secs = parser.parse_int(secs_tok, 30, 600)
    load = parser.parse_int(load_tok, 1, 10)
    if secs is None or load is None:
        return "ERR ARG"
    if state.get_exercise(eid) is not None:
        return "ERR DUP"
    if state.exercise_count() >= store.MAX_EXERCISES:
        return "ERR LIMIT"
    exercise = store.Exercise(eid, name, sport, secs, load)
    state.add_exercise(exercise)
    hist.push({"kind": "EXERCISE", "eid": eid})
    return "OK EXERCISE " + eid


def log_injury(state, hist, tokens):
    if not parser.arity(tokens, 6):
        return "ERR ARG"
    iid, aid, kind, sev_tok, days_tok = tokens[1:]
    if not (parser.is_name(iid) and parser.is_name(aid) and parser.is_name(kind)):
        return "ERR ARG"
    severity = parser.parse_int(sev_tok, 1, 10)
    days = parser.parse_int(days_tok, 0, 3650)
    if severity is None or days is None:
        return "ERR ARG"
    if state.get_injury(iid) is not None:
        return "ERR DUP"
    if state.get_athlete(aid) is None:
        return "ERR NOENT"
    injury = store.Injury(iid, aid, kind, severity, days)
    state.add_injury(injury)
    hist.push({"kind": "INJURY", "iid": iid})
    return "OK INJURY " + iid


def update_progress(state, hist, tokens):
    if not parser.arity(tokens, 3):
        return "ERR ARG"
    iid = tokens[1]
    delta = parser.parse_int(tokens[2], -100, 100)
    if not parser.is_name(iid) or delta is None:
        return "ERR ARG"
    record = state.get_injury(iid)
    if record is None:
        return "ERR NOENT"
    updated = record.recovery + delta
    if updated < 0 or updated > 100:
        return "ERR RANGE"
    hist.push({"kind": "PROGRESS", "iid": iid, "recovery": record.recovery})
    record.recovery = updated
    return "OK PROGRESS %s %d" % (iid, updated)


def plan_routine(state, hist, tokens):
    if not parser.arity(tokens, 3):
        return "ERR ARG"
    aid = tokens[1]
    budget = parser.parse_int(tokens[2], 60, 1800)
    if not parser.is_name(aid) or budget is None:
        return "ERR ARG"
    athlete = state.get_athlete(aid)
    if athlete is None:
        return "ERR NOENT"
    hist.push({
        "kind": "ROUTINE",
        "aid": aid,
        "plan_secs": athlete.plan_secs,
        "plan_value": athlete.plan_value,
    })
    ids, total_secs, total_value = ranking.select_plan(state, athlete, budget)
    athlete.plan_secs = total_secs
    athlete.plan_value = total_value
    return "ROUTINE %s %d %d %d %s" % (
        aid,
        len(ids),
        total_secs,
        total_value,
        parser.join_ids(ids),
    )
