"""Mutation policy, assignment checks and balancing thresholds."""

from domain import build_employee, build_task, STATUS_DONE, STATUS_OPEN, utilization
from lexer import CommandError, as_id, as_int, as_name, as_status, reject_extra, require


class OperationEngine:
    """Applies validated commands to a registry and records journal entries."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create an employee and reject duplicate or extra fields."""
        reject_extra(args, ("emp", "name", "capacity", "skill"))
        emp_raw, name_raw, cap_raw, skill_raw = require(args, "emp", "name", "capacity", "skill")
        emp_id = as_id(emp_raw, "emp")
        name = as_name(name_raw)
        capacity = as_int(cap_raw, 1, 1000)
        skill = as_int(skill_raw, 1, 100)
        if self.registry.employee(emp_id) is not None:
            raise CommandError("DUPLICATE")
        self.journal.record(self.registry)
        self.registry.add_employee(build_employee(emp_id, name, capacity, skill))
        return [f"OK REGISTER emp={emp_id} name={name} capacity={capacity} skill={skill}"]

    def assign(self, args):
        """Assign a new OPEN task after enforcing capacity."""
        reject_extra(args, ("task", "emp", "effort", "priority"))
        task_raw, emp_raw, effort_raw, priority_raw = require(args, "task", "emp", "effort", "priority")
        task_id = as_id(task_raw, "task")
        emp_id = as_id(emp_raw, "emp")
        effort = as_int(effort_raw, 1, 1000)
        priority = as_int(priority_raw, 1, 5)
        employee = self.registry.employee(emp_id)
        if employee is None or self.registry.task(task_id) is not None:
            raise CommandError("NOT_FOUND" if employee is None else "DUPLICATE")
        current = self.registry.load(emp_id)
        if not employee.has_room(current, effort):
            raise CommandError("OVERLOAD")
        self.journal.record(self.registry)
        self.registry.add_task(build_task(task_id, emp_id, effort, priority))
        load = current + effort
        return [f"OK ASSIGN task={task_id} emp={emp_id} load={load} util={utilization(load, employee.capacity)}"]

    def update(self, args):
        """Branch between capacity maintenance and task state changes."""
        if "emp" in args:
            reject_extra(args, ("emp", "capacity"))
            emp_raw, cap_raw = require(args, "emp", "capacity")
            emp_id = as_id(emp_raw, "emp")
            capacity = as_int(cap_raw, 1, 1000)
            employee = self.registry.employee(emp_id)
            if employee is None:
                raise CommandError("NOT_FOUND")
            load = self.registry.load(emp_id)
            if load > capacity:
                raise CommandError("OVERLOAD")
            self.journal.record(self.registry)
            employee.capacity = capacity
            return [f"OK UPDATE emp={emp_id} capacity={capacity} load={load}"]
        reject_extra(args, ("task", "status"))
        task_raw, status_raw = require(args, "task", "status")
        task_id = as_id(task_raw, "task")
        status = as_status(status_raw)
        task = self.registry.task(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        if task.status == status:
            return [f"OK UPDATE task={task_id} status={status} unchanged=1"]
        employee = self.registry.employee(task.emp_id)
        load = self.registry.load(task.emp_id)
        if status == STATUS_OPEN and load + task.effort > employee.capacity:
            raise CommandError("OVERLOAD")
        self.journal.record(self.registry)
        task.status = status
        delta = task.effort if status == STATUS_DONE else -task.effort
        final_load = load - delta if status == STATUS_DONE else load + task.effort
        return [f"OK UPDATE task={task_id} status={status} load={final_load}"]

    def remove(self, args):
        """Remove one employee with their tasks, or one standalone task."""
        if "emp" in args:
            reject_extra(args, ("emp",))
            emp_id = as_id(require(args, "emp")[0], "emp")
            if self.registry.employee(emp_id) is None:
                raise CommandError("NOT_FOUND")
            self.journal.record(self.registry)
            owned = self.registry.employee_tasks(emp_id)
            for task in owned:
                self.registry.tasks.pop(task.task_id, None)
            self.registry.employees.pop(emp_id, None)
            return [f"OK REMOVE emp={emp_id} tasks={len(owned)}"]
        reject_extra(args, ("task",))
        task_id = as_id(require(args, "task")[0], "task")
        task = self.registry.task(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        self.journal.record(self.registry)
        self.registry.tasks.pop(task_id, None)
        return [f"OK REMOVE task={task_id} emp={task.emp_id}"]
