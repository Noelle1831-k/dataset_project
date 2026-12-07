"""Planner mutations: INIT, ADD, UPDATE, REMOVE and LOG."""

import parser
import store
import history
import ranking


def init_planner(state, tokens):
    if state["ready"]:
        return "ERR ALREADY_INIT"
    if len(tokens) != 4:
        return "ERR SYNTAX"
    sport = parser.parse_choice(tokens[1], parser.SPORTS)
    if sport is None:
        return "ERR BAD_SPORT"
    goal = parser.parse_choice(tokens[2], parser.GOALS)
    if goal is None:
        return "ERR BAD_GOAL"
    target = parser.in_range(tokens[3], 1, 10000)
    if target is None:
        return "ERR BAD_ARG"
    state["ready"] = True
    state["sport"] = sport
    state["goal"] = goal
    state["target"] = target
    state["exercises"] = []
    state["history"] = []
    return "OK INIT %s %s target=%d" % (sport, goal, target)


def add_exercise(state, tokens):
    if not state["ready"]:
        return "ERR NO_INIT"
    if len(tokens) != 7:
        return "ERR SYNTAX"
    ex_id = parser.parse_id(tokens[1])
    if ex_id is None:
        return "ERR BAD_ID"
    kind = parser.parse_choice(tokens[2], parser.TYPES)
    if kind is None:
        return "ERR BAD_TYPE"
    sets_count = parser.in_range(tokens[3], 1, 20)
    reps = parser.in_range(tokens[4], 0, 500)
    load = parser.in_range(tokens[5], 0, 500)
    duration = parser.in_range(tokens[6], 1, 600)
    if None in (sets_count, reps, load, duration):
        return "ERR BAD_ARG"
    if store.lookup(state, ex_id) is not None:
        return "ERR DUP_ID"
    record = store.create_record(ex_id, kind, sets_count, reps, load, duration)
    if not store.insert(state, record):
        return "ERR LIMIT"
    history.record(state, "ADD", ex_id, None)
    return "OK ADD %s" % ex_id


def update_exercise(state, tokens):
    if not state["ready"]:
        return "ERR NO_INIT"
    if len(tokens) != 6:
        return "ERR SYNTAX"
    ex_id = parser.parse_id(tokens[1])
    if ex_id is None:
        return "ERR BAD_ID"
    target = store.lookup(state, ex_id)
    if target is None:
        return "ERR NOT_FOUND"
    sets_count = parser.in_range(tokens[2], 1, 20)
    reps = parser.in_range(tokens[3], 0, 500)
    load = parser.in_range(tokens[4], 0, 500)
    duration = parser.in_range(tokens[5], 1, 600)
    if None in (sets_count, reps, load, duration):
        return "ERR BAD_ARG"
    history.record(state, "UPDATE", ex_id, store.clone(target))
    target["sets"] = sets_count
    target["reps"] = reps
    target["load"] = load
    target["duration"] = duration
    return "OK UPDATE %s" % ex_id


def remove_exercise(state, tokens):
    if not state["ready"]:
        return "ERR NO_INIT"
    if len(tokens) != 2:
        return "ERR SYNTAX"
    ex_id = parser.parse_id(tokens[1])
    if ex_id is None:
        return "ERR BAD_ID"
    target = store.lookup(state, ex_id)
    if target is None:
        return "ERR NOT_FOUND"
    history.record(state, "REMOVE", ex_id, store.clone(target))
    store.delete(state, ex_id)
    return "OK REMOVE %s" % ex_id


def log_session(state, tokens):
    if not state["ready"]:
        return "ERR NO_INIT"
    if len(tokens) != 4:
        return "ERR SYNTAX"
    ex_id = parser.parse_id(tokens[1])
    if ex_id is None:
        return "ERR BAD_ID"
    target = store.lookup(state, ex_id)
    if target is None:
        return "ERR NOT_FOUND"
    actual_reps = parser.in_range(tokens[2], 0, 5000)
    rpe = parser.in_range(tokens[3], 1, 10)
    if actual_reps is None or rpe is None:
        return "ERR BAD_ARG"
    snap = store.clone(target)
    history.record(state, "LOG", ex_id, snap)
    target["sessions"] += 1
    target["total_reps"] += actual_reps
    if rpe > target["rpe_max"]:
        target["rpe_max"] = rpe
    score = ranking.record_score(target)
    return "OK LOG %s sessions=%d reps=%d score=%d" % (
        ex_id, target["sessions"], target["total_reps"], score)
