"""Indexed repositories and aggregate counters for employees and tasks."""

from domain import Employee, Task, STATUS_OPEN, active_effort


class Registry:
    """Owns live entities and supplies deterministic lookup helpers."""

    def __init__(self):
        self.employees = {}
        self.tasks = {}

    def add_employee(self, employee):
        """Insert an employee, returning False when the id already exists."""
        if employee.emp_id in self.employees:
            return False
        self.employees[employee.emp_id] = employee
        return True

    def add_task(self, task):
        """Insert a task, returning False for a duplicate task id."""
        if task.task_id in self.tasks or task.emp_id not in self.employees:
            return False
        self.tasks[task.task_id] = task
        return True

    def employee(self, emp_id):
        """Find one employee by exact identifier."""
        return self.employees.get(emp_id)

    def task(self, task_id):
        """Find one task by exact identifier."""
        return self.tasks.get(task_id)

    def employee_tasks(self, emp_id):
        """Return all tasks belonging to an employee in task-id order."""
        return [self.tasks[key] for key in sorted(self.tasks) if self.tasks[key].emp_id == emp_id]

    def load(self, emp_id):
        """Compute the employee's current open effort."""
        return active_effort(self.employee_tasks(emp_id))

    def counts(self):
        """Return aggregate employee, task and open-task counters."""
        open_count = sum(1 for task in self.tasks.values() if task.status == STATUS_OPEN)
        return len(self.employees), len(self.tasks), open_count

    def sorted_employees(self):
        """Yield employees ordered by ascending identifier."""
        return [self.employees[key] for key in sorted(self.employees)]

    def snapshot(self):
        """Copy both indexes so a journal entry is fully detached."""
        emp_copy = {key: Employee(value.emp_id, value.name, value.capacity, value.skill)
                    for key, value in self.employees.items()}
        task_copy = {key: Task(value.task_id, value.emp_id, value.effort,
                               value.priority, value.status)
                     for key, value in self.tasks.items()}
        return emp_copy, task_copy

    def restore(self, snapshot):
        """Replace current indexes with a previously recorded snapshot."""
        employees, tasks = snapshot
        self.employees = employees
        self.tasks = tasks
