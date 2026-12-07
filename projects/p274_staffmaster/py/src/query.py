"""Predicate filtering and ordered workforce scans."""
from parser import parse_int, parse_role


def matches(employee, role, min_skill, min_morale):
    if role != "ALL" and employee.role != role:
        return False
    if employee.skill < min_skill:
        return False
    if employee.morale < min_morale:
        return False
    return True


def filter_employees(state, role_token, min_skill, min_morale):
    role = "ALL" if role_token.upper() == "ALL" else parse_role(role_token)
    low_skill = parse_int(min_skill, 0, 100)
    low_morale = parse_int(min_morale, 0, 100)
    found = []
    for employee in state.employees:
        if matches(employee, role, low_skill, low_morale):
            found.append(employee)
    found.sort(key=lambda employee: employee.eid)
    return found
