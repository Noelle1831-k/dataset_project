"""Domain constants, employee entity and integer-derived indicators."""
ROLES = ("engineer", "sales", "support")
STATUSES = ("ACTIVE", "STAR", "AT_RISK")
METRICS = ("skill", "perf", "sat")
SKILL_MIN, SKILL_MAX = 0, 100
SAT_BASE = 50


class Employee:
    def __init__(self, eid, role, skill, salary):
        self.eid = eid
        self.role = role
        self.skill = skill
        self.salary = salary
        self.load = 0
        self.task = "-"
        self.rating = 0
        self.satisfaction = SAT_BASE + skill // 2
        self.trained = 0
        self.assignments = 0

    def performance(self):
        value = self.skill - self.load // 2 + self.satisfaction // 10
        return max(0, min(100, value))

    def status(self):
        if self.performance() >= 80 and self.satisfaction >= 60:
            return "STAR"
        if self.load > 80 or self.satisfaction < 45:
            return "AT_RISK"
        return "ACTIVE"

    def clone(self):
        other = Employee(self.eid, self.role, self.skill, self.salary)
        other.load = self.load
        other.task = self.task
        other.rating = self.rating
        other.satisfaction = self.satisfaction
        other.trained = self.trained
        other.assignments = self.assignments
        return other


def build_employee(eid, role, skill, salary):
    if role not in ROLES:
        return None
    if skill < SKILL_MIN or skill > SKILL_MAX:
        return None
    if salary < 10 or salary > 1000:
        return None
    return Employee(eid, role, skill, salary)


def clamp(value, low, high):
    return max(low, min(high, value))


def format_employee(emp):
    return "EMP id=%s role=%s skill=%d salary=%d load=%d perf=%d sat=%d status=%s" % (
        emp.eid, emp.role, emp.skill, emp.salary, emp.load,
        emp.performance(), emp.satisfaction, emp.status())
