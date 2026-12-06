"""State transitions: create, update, delete, goal changes and session logs."""

import history
from parser import (arity, in_range, parse_equip, parse_goal, parse_int,
                    parse_level, parse_muscle, valid_id)
from store import Exercise, Log


def _num(tokens, index):
    """Parse one positional integer token, returning None on failure."""
    if index >= len(tokens):
        return None
    return parse_int(tokens[index])


def add_exercise(store, tokens):
    """ADDEX id name muscle equip intensity minutes sets cal"""
    if not arity(tokens, 9):
        return ["ERR ARG"]
    exid = tokens[1]
    if not valid_id(exid):
        return ["ERR ID"]
    name = tokens[2]
    if len(name) < 1 or len(name) > 24:
        return ["ERR ARG"]
    muscle = parse_muscle(tokens[3])
    if muscle is None:
        return ["ERR MUSCLE"]
    equip = parse_equip(tokens[4])
    if equip is None:
        return ["ERR EQUIP"]
    numbers = [_num(tokens, 5), _num(tokens, 6), _num(tokens, 7), _num(tokens, 8)]
    for value in numbers:
        if value is None:
            return ["ERR ARG"]
    intensity, minutes, sets, cal = numbers
    if not in_range(intensity, 1, 5):
        return ["ERR RANGE"]
    if not in_range(minutes, 5, 180):
        return ["ERR RANGE"]
    if not in_range(sets, 1, 10):
        return ["ERR RANGE"]
    if not in_range(cal, 0, 500):
        return ["ERR RANGE"]
    if store.get(exid) is not None:
        return ["ERR DUP"]
    ex = Exercise(exid, name, muscle, equip, intensity, minutes, sets, cal)
    store.add(ex)
    history.push(store, history.record_add(ex))
    return ["OK ADDEX " + exid]


def update_exercise(store, tokens):
    """UPDEX id intensity minutes sets cal"""
    if not arity(tokens, 6):
        return ["ERR ARG"]
    numbers = [_num(tokens, 2), _num(tokens, 3), _num(tokens, 4), _num(tokens, 5)]
    for value in numbers:
        if value is None:
            return ["ERR ARG"]
    intensity, minutes, sets, cal = numbers
    if not in_range(intensity, 1, 5) or not in_range(minutes, 5, 180):
        return ["ERR RANGE"]
    if not in_range(sets, 1, 10) or not in_range(cal, 0, 500):
        return ["ERR RANGE"]
    exid = tokens[1]
    if not valid_id(exid):
        return ["ERR ID"]
    ex = store.get(exid)
    if ex is None:
        return ["ERR NOEX"]
    history.push(store, history.record_update(ex.snapshot()))
    ex.intensity = intensity
    ex.minutes = minutes
    ex.sets = sets
    ex.cal = cal
    return ["OK UPDEX " + exid]


def delete_exercise(store, tokens):
    """DELEX id"""
    if not arity(tokens, 2):
        return ["ERR ARG"]
    exid = tokens[1]
    if not valid_id(exid):
        return ["ERR ID"]
    ex = store.get(exid)
    if ex is None:
        return ["ERR NOEX"]
    history.push(store, history.record_delete(ex))
    store.remove(exid)
    return ["OK DELEX " + exid]


def set_goal(store, tokens):
    """SETGOAL goal level equip"""
    if not arity(tokens, 4):
        return ["ERR ARG"]
    goal = parse_goal(tokens[1])
    if goal is None:
        return ["ERR GOAL"]
    level = parse_level(tokens[2])
    if level is None:
        return ["ERR LEVEL"]
    equip = parse_equip(tokens[3])
    if equip is None:
        return ["ERR EQUIP"]
    history.push(store, history.record_goal(store.goal, store.level, store.equip))
    store.set_goal(goal, level, equip)
    return ["OK GOAL " + goal + " " + tokens[2] + " " + tokens[3]]


def log_session(store, tokens):
    """LOG day exid minutes"""
    if not arity(tokens, 4):
        return ["ERR ARG"]
    day = _num(tokens, 1)
    minutes = _num(tokens, 3)
    if day is None or minutes is None:
        return ["ERR ARG"]
    if not in_range(day, 1, 366) or not in_range(minutes, 1, 300):
        return ["ERR RANGE"]
    exid = tokens[2]
    if not valid_id(exid):
        return ["ERR ID"]
    ex = store.get(exid)
    if ex is None:
        return ["ERR NOEX"]
    kcal = (ex.cal * minutes) // 30
    log = Log(day, exid, minutes, kcal)
    store.logs.append(log)
    history.push(store, history.record_log(log))
    return ["OK LOG " + str(day) + " " + exid + " " + str(kcal)]
