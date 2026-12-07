"""State transitions for hiring, personnel actions and weekly simulation."""
from parser import (CommandError, clamp, parse_int, parse_role, parse_task,
                    valid_token)
from store import Employee, add_employee, find_employee, payroll_total


def require_ready(state):
    if not state.ready:
        raise CommandError("STATE")


def hire(state, args):
    require_ready(state)
    if len(args) != 6:
        raise CommandError("ARG")
    eid, name, role_token, skill_token, salary_token, morale_token = args
    if not valid_token(eid) or not valid_token(name):
        raise CommandError("TOKEN")
    if find_employee(state, eid) >= 0:
        raise CommandError("DUP")
    if len(state.employees) >= state.capacity:
        raise CommandError("FULL")
    role = parse_role(role_token)
    skill = parse_int(skill_token, 0, 100)
    salary = parse_int(salary_token, 1, 5000)
    morale = parse_int(morale_token, 0, 100)
    employee = Employee(eid, name, role, skill, salary, morale)
    add_employee(state, employee)
    return eid


def _unknown_action(action):
    raise CommandError("ACTION")


def act(state, eid, action, args):
    require_ready(state)
    index = find_employee(state, eid)
    if index < 0:
        raise CommandError("ID")
    employee = state.employees[index]
    if action == "train":
        if len(args) != 1:
            raise CommandError("ARG")
        amount = parse_int(args[0], 1, 20)
        if employee.skill >= 100:
            raise CommandError("LIMIT")
        cost = amount * 75
        if state.budget < cost:
            raise CommandError("FUNDS")
        state.budget -= cost
        employee.skill = clamp(employee.skill + amount, 0, 100)
        return "train"
    if action == "feedback":
        if len(args) != 1:
            raise CommandError("ARG")
        delta = parse_int(args[0], -20, 20)
        employee.morale = clamp(employee.morale + delta, 0, 100)
        return "feedback"
    if action == "assign":
        if len(args) != 2:
            raise CommandError("ARG")
        employee.task = parse_task(args[0])
        employee.hours = parse_int(args[1], 1, 80)
        return "assign"
    _unknown_action(action)


def fire(state, eid):
    require_ready(state)
    index = find_employee(state, eid)
    if index < 0:
        raise CommandError("ID")
    state.employees.pop(index)
    return eid


def tick(state, weeks):
    require_ready(state)
    payroll = payroll_total(state)
    cost = payroll * weeks
    if state.budget < cost:
        raise CommandError("FUNDS")
    for _ in range(weeks):
        for employee in state.employees:
            fatigue = 1
            if employee.hours > 50:
                fatigue += 2
            elif employee.hours >= 30:
                fatigue += 1
            if employee.morale < 25:
                fatigue += 1
            employee.morale = clamp(employee.morale - fatigue, 0, 100)
            if employee.task != "IDLE":
                employee.skill = clamp(employee.skill + employee.hours // 16, 0, 100)
        state.budget -= payroll
        state.week += 1
    return payroll
