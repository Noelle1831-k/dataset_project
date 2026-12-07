from store import sorted_employees


def employee_line(emp):
    status = emp.task
    if status == "":
        status = "-"
    return (
        f"E {emp.id} {emp.role} {emp.skill} {emp.perf} {emp.wage} "
        f"{emp.trainings} {emp.completed} {status} {emp.priority} {emp.effort}"
    )


def list_records(state):
    records = []
    for emp in sorted_employees(state):
        records.append(employee_line(emp))
    return records


def query_role(state, role):
    matches = []
    for emp in sorted_employees(state):
        if emp.role == role:
            matches.append(emp)
    return matches


def query_min_perf(state, minimum):
    matches = []
    for emp in sorted_employees(state):
        if emp.perf >= minimum:
            matches.append(emp)
    return matches


def find_id(state, emp_id):
    for emp in state["employees"]:
        if emp.id == emp_id:
            return emp
    return None


def is_idle(emp):
    if emp.task == "-" or emp.task == "":
        return True
    return False
