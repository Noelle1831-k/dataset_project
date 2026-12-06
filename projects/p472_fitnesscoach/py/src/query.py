"""Library filtering and range scans for the FIND command."""

from parser import MUSCLES, EQUIPS, parse_int, muscle_rank
from store import find_ex


def matches(exercise, muscle, equip, floor):
    if muscle != "*" and exercise.muscle != muscle:
        return False
    if equip != "*" and exercise.equip != equip:
        return False
    return exercise.intensity >= floor


def sort_key(exercise):
    return (-exercise.intensity, -exercise.cal, exercise.eid)


def scan(state, muscle, equip, floor):
    rows = []
    for exercise in state.exercises.values():
        if matches(exercise, muscle, equip, floor):
            rows.append(exercise)
    rows.sort(key=sort_key)
    return rows


def cmd_find(state, args):
    if len(args) != 4:
        return ["ERR ARG"]
    muscle, equip = args[1], args[2]
    if muscle != "*" and muscle_rank(muscle) >= len(MUSCLES):
        return ["ERR ARG"]
    if equip != "*" and equip not in EQUIPS:
        return ["ERR ARG"]
    floor = parse_int(args[3], 1, 5)
    if floor is None:
        return ["ERR ARG"]
    rows = scan(state, muscle, equip, floor)
    lines = ["FIND %d" % len(rows)]
    for exercise in rows:
        lines.append("EX %s %s %s %s %d %d %d" % (
            exercise.eid, exercise.name, exercise.muscle, exercise.equip,
            exercise.duration, exercise.intensity, exercise.cal))
    return lines
