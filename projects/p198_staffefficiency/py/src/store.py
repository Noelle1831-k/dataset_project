class Employee:
    __slots__ = ("id", "role", "skill", "perf", "wage", "trainings", "completed", "task", "priority", "effort")

    def __init__(self, emp_id, role, skill, wage):
        self.id = emp_id
        self.role = role
        self.skill = skill
        self.perf = 50
        self.wage = wage
        self.trainings = 0
        self.completed = 0
        self.task = "-"
        self.priority = 0
        self.effort = 0

    def clone(self):
        copy = Employee(self.id, self.role, self.skill, self.wage)
        copy.perf = self.perf
        copy.trainings = self.trainings
        copy.completed = self.completed
        copy.task = self.task
        copy.priority = self.priority
        copy.effort = self.effort
        return copy


def create_state(budget, capacity):
    return {
        "budget": budget,
        "capacity": capacity,
        "step": 0,
        "employees": [],
        "history": [],
        "initialized": True,
    }


def find_employee(state, emp_id):
    for emp in state["employees"]:
        if emp.id == emp_id:
            return emp
    return None


def remove_employee(state, emp_id):
    for index, emp in enumerate(state["employees"]):
        if emp.id == emp_id:
            del state["employees"][index]
            return emp
    return None


def sorted_employees(state):
    return sorted(state["employees"], key=lambda emp: emp.id)


def total_wage(state):
    total = 0
    for emp in state["employees"]:
        total += emp.wage
    return total


def active_tasks(state):
    count = 0
    for emp in state["employees"]:
        if emp.task != "-":
            count += 1
    return count
