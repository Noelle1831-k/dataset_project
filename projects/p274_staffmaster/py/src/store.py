"""Entity containers and indexed lookup for the simulated company."""
from dataclasses import dataclass, field


@dataclass
class Employee:
    eid: str
    name: str
    role: str
    skill: int
    salary: int
    morale: int
    task: str = "IDLE"
    hours: int = 40

    def clone(self):
        return Employee(self.eid, self.name, self.role, self.skill,
                        self.salary, self.morale, self.task, self.hours)


@dataclass
class State:
    capacity: int = 0
    budget: int = 0
    week: int = 0
    ready: bool = False
    employees: list = field(default_factory=list)


def fresh_state(capacity, budget):
    return State(capacity=capacity, budget=budget, week=0, ready=True, employees=[])


def find_employee(state, eid):
    for index, employee in enumerate(state.employees):
        if employee.eid == eid:
            return index
    return -1


def add_employee(state, employee):
    state.employees.append(employee)
    return len(state.employees) - 1


def remove_index(state, index):
    return state.employees.pop(index)


def payroll_total(state):
    total = 0
    for employee in state.employees:
        total += employee.salary
    return total
