"""Deterministic productivity scoring, ranking and top-K formatting."""
from parser import clamp, task_bonus


def productivity(employee):
    base = (employee.skill * employee.morale) // 100
    bonus = task_bonus(employee.task)
    drift = abs(employee.hours - 40) // 10
    return clamp(base + bonus - drift, 0, 120)


def ranked(state):
    return sorted(state.employees,
                  key=lambda employee: (-productivity(employee), employee.eid))


def top(state, count):
    ordered = ranked(state)
    return ordered[:count]


def top_line(state, count):
    chosen = top(state, count)
    parts = []
    for employee in chosen:
        parts.append(employee.eid + ":" + str(productivity(employee)))
    suffix = (" " + " ".join(parts)) if parts else ""
    return "OK TOP " + str(len(chosen)) + suffix
