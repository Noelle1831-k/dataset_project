"""Aggregate statistics and stable report line formatting."""
from ranking import productivity
from store import payroll_total


def average(values):
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def stats_line(state):
    count = len(state.employees)
    skills = [employee.skill for employee in state.employees]
    moods = [employee.morale for employee in state.employees]
    prods = [productivity(employee) for employee in state.employees]
    role_totals = {}
    for employee in state.employees:
        role_totals[employee.role] = role_totals.get(employee.role, 0) + productivity(employee)
    best_role = "-"
    best_total = -1
    for role in sorted(role_totals):
        if role_totals[role] > best_total:
            best_total = role_totals[role]
            best_role = role
    return ("OK STATS count=" + str(count) + " avg_skill=" + str(average(skills))
            + " avg_morale=" + str(average(moods)) + " payroll="
            + str(payroll_total(state)) + " avg_prod=" + str(average(prods))
            + " total_prod=" + str(sum(prods)) + " top_role=" + best_role)


def state_line(state):
    return ("OK STATE count=" + str(len(state.employees)) + " capacity="
            + str(state.capacity) + " budget=" + str(state.budget)
            + " week=" + str(state.week))


def filter_line(found):
    text = "OK FILTER " + str(len(found))
    for employee in found:
        text += " " + employee.eid
    return text


def tick_line(state, payroll):
    prods = [productivity(employee) for employee in state.employees]
    return ("OK TICK week=" + str(state.week) + " payroll=" + str(payroll)
            + " budget=" + str(state.budget) + " avg_prod=" + str(average(prods)))
