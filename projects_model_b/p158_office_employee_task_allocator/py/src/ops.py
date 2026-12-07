"""Stateful allocation operations, assignment policy and auto-scheduling."""

from lexer import CliError, check_keys, int_field, str_field
from domain import (
    Employee,
    Task,
    STATUS_COMPLETE,
    STATUS_OPEN,
    advance,
    bind,
    eligibility,
)


class OperationEngine:
    """Mutating commands; every commit appends exactly one undo record."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, fields):
        """Create an employee with a skill grade and capacity ceiling."""
        check_keys(fields, {"emp", "name", "skill", "capacity"})
        ident = str_field(fields, "emp", 16)
        name = str_field(fields, "name", 24)
        skill = int_field(fields, "skill", 0, 100)
        capacity = int_field(fields, "capacity", 0, 80)
        self.repo.add_employee(Employee(ident, name, skill, capacity))
        self.journal.push({"op": "ADD_EMP", "ident": ident})
        return ["OK REGISTER emp=%s skill=%d capacity=%d" % (ident, skill, capacity)]

    def add_task(self, fields):
        """Create an unassigned task in the open backlog."""
        check_keys(fields, {"task", "title", "skill", "effort", "priority"})
        ident = str_field(fields, "task", 16)
        title = str_field(fields, "title", 24)
        skill = int_field(fields, "skill", 0, 100)
        effort = int_field(fields, "effort", 1, 40)
        priority = int_field(fields, "priority", 1, 5)
        self.repo.add_task(Task(ident, title, skill, effort, priority))
        self.journal.push({"op": "ADD_TASK", "ident": ident})
        return ["OK ADD task=%s skill=%d effort=%d priority=%d" % (ident, skill, effort, priority)]

    def assign(self, fields, emit=True):
        """Place one open task on an eligible employee."""
        check_keys(fields, {"task", "emp"})
        task_id = str_field(fields, "task", 16)
        emp_id = str_field(fields, "emp", 16)
        task = self.repo.task(task_id)
        employee = self.repo.employee(emp_id)
        if not task.is_open():
            raise CliError("STATE")
        blocker = eligibility(employee, task)
        if blocker is not None:
            raise CliError(blocker)
        bind(employee, task)
        self.journal.push(
            {"op": "BIND", "task": task_id, "emp": emp_id, "progress": 0}
        )
        if not emit:
            return []
        return [
            "OK ASSIGN task=%s emp=%s load=%d/%d"
            % (task_id, emp_id, employee.load, employee.capacity)
        ]

    def auto_schedule(self, fields):
        """Greedy batch placement over the open backlog."""
        check_keys(fields, set())
        backlog = [task for task in self.repo.tasks.values() if task.is_open()]
        backlog.sort(key=lambda task: (-task.priority, -task.skill, task.ident))
        lines = []
        assigned = 0
        skipped = 0
        for task in backlog:
            best = None
            best_key = None
            for employee in self.repo.employees.values():
                if eligibility(employee, task) is not None:
                    continue
                key = (employee.skill - task.skill, employee.load, employee.ident)
                if best_key is None or key < best_key:
                    best = employee
                    best_key = key
            if best is None:
                skipped += 1
                continue
            bind(best, task)
            self.journal.push(
                {"op": "BIND", "task": task.ident, "emp": best.ident, "progress": 0}
            )
            assigned += 1
            lines.append(
                "ASSIGN task=%s emp=%s load=%d/%d"
                % (task.ident, best.ident, best.load, best.capacity)
            )
        lines.append("AUTO assigned=%d skipped=%d" % (assigned, skipped))
        return lines

    def progress(self, fields):
        """Advance a task's completion percentage and free capacity on finish."""
        check_keys(fields, {"task", "delta"})
        task_id = str_field(fields, "task", 16)
        delta = int_field(fields, "delta", 1, 100)
        task = self.repo.task(task_id)
        if not task.is_active():
            raise CliError("STATE")
        previous = task.progress
        previous_status = task.status
        status = advance(task, delta)
        record = {
            "op": "PROGRESS",
            "task": task_id,
            "progress": previous,
            "status": previous_status,
            "emp": task.owner,
            "freed": 0,
        }
        if status == STATUS_COMPLETE:
            employee = self.repo.employee(task.owner)
            employee.load -= task.effort
            if employee.load < 0:
                employee.load = 0
            record["freed"] = task.effort
        self.journal.push(record)
        return [
            "OK PROGRESS task=%s progress=%d status=%s"
            % (task_id, task.progress, task.status)
        ]

    def remove(self, fields):
        """Delete an idle employee or a task that is not in flight."""
        check_keys(fields, {"emp", "task"})
        if not fields:
            raise CliError("MISSING_ARG")
        if "emp" in fields and "task" in fields:
            raise CliError("SYNTAX")
        if "emp" in fields:
            return self._remove_employee(str_field(fields, "emp", 16))
        return self._remove_task(str_field(fields, "task", 16))

    def _remove_employee(self, ident):
        employee = self.repo.employee(ident)
        if employee.tasks > 0:
            raise CliError("BUSY")
        self.journal.push(
            {
                "op": "DEL_EMP",
                "ident": employee.ident,
                "name": employee.name,
                "skill": employee.skill,
                "capacity": employee.capacity,
                "load": employee.load,
                "tasks": employee.tasks,
            }
        )
        self.repo.drop_employee(ident)
        return ["OK REMOVE emp=%s" % ident]

    def _remove_task(self, ident):
        task = self.repo.task(ident)
        if task.is_active():
            raise CliError("BUSY")
        self.journal.push(
            {
                "op": "DEL_TASK",
                "ident": task.ident,
                "title": task.title,
                "skill": task.skill,
                "effort": task.effort,
                "priority": task.priority,
                "owner": task.owner or "",
                "progress": task.progress,
                "status": task.status,
            }
        )
        self.repo.drop_task(ident)
        if task.owner:
            owner = self.repo.employee(task.owner)
            if owner.tasks > 0:
                owner.tasks -= 1
        return ["OK REMOVE task=%s" % ident]
