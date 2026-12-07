import history
from store import Employee, find_employee, remove_employee, total_wage

PROGRAMS = {
    1: (50, 4, 2),
    2: (100, 7, 3),
    3: (150, 10, 5),
}


class MutationError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _record(state, label):
    history.record(state, label)


def hire(state, emp_id, role, skill, wage):
    if find_employee(state, emp_id) is not None:
        raise MutationError("DUP")
    if len(state["employees"]) >= state["capacity"]:
        raise MutationError("CAP")
    _record(state, "HIRE")
    state["employees"].append(Employee(emp_id, role, skill, wage))


def assign(state, emp_id, task, priority, effort):
    emp = find_employee(state, emp_id)
    if emp is None:
        raise MutationError("NOEMP")
    if emp.task != "-":
        raise MutationError("BUSY")
    _record(state, "ASSIGN")
    emp.task = task
    emp.priority = priority
    emp.effort = effort


def feedback(state, emp_id, delta):
    emp = find_employee(state, emp_id)
    if emp is None:
        raise MutationError("NOEMP")
    _record(state, "FEEDBACK")
    emp.perf = min(100, max(0, emp.perf + delta))
    return emp.perf


def train(state, emp_id, program):
    emp = find_employee(state, emp_id)
    if emp is None:
        raise MutationError("NOEMP")
    cost, skill_gain, perf_gain = PROGRAMS[program]
    if state["budget"] < cost:
        raise MutationError("BUDGET")
    _record(state, "TRAIN")
    state["budget"] -= cost
    emp.trainings += 1
    emp.skill = min(100, emp.skill + skill_gain)
    emp.perf = min(100, emp.perf + perf_gain)
    return emp.skill


def fire(state, emp_id):
    emp = find_employee(state, emp_id)
    if emp is None:
        raise MutationError("NOEMP")
    _record(state, "FIRE")
    remove_employee(state, emp_id)


def tick(state):
    payroll = total_wage(state)
    if payroll > state["budget"]:
        raise MutationError("BUDGET")
    _record(state, "TICK")
    completed_now = 0
    for emp in state["employees"]:
        if emp.task != "-":
            progress = 1 + emp.skill // 20
            if emp.effort <= progress:
                old_priority = emp.priority
                emp.task = "-"
                emp.priority = 0
                emp.effort = 0
                emp.completed += 1
                emp.perf = min(100, emp.perf + 2 + old_priority * 2)
                completed_now += 1
            else:
                emp.effort -= progress
        else:
            emp.perf = max(0, emp.perf - 1)
    state["budget"] -= payroll
    state["step"] += 1
    return completed_now
