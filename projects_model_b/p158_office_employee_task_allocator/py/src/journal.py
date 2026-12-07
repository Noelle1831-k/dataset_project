"""Transaction journal: undo records, depth tracking and rollback replay."""

from domain import Employee, Task


class JournalLog:
    """Append-only undo log whose records reverse one mutation each."""

    def __init__(self, repo):
        self.repo = repo
        self.records = []

    def push(self, record):
        """Append one undo record for a committed mutation."""
        self.records.append(record)

    def depth(self):
        """Number of replayable records still on the journal."""
        return len(self.records)

    def rollback(self, count):
        """Undo up to `count` records in reverse order; return undone total."""
        undone = 0
        while undone < count and self.records:
            record = self.records.pop()
            self._undo(record)
            undone += 1
        return undone

    def _undo(self, record):
        """Replay a single undo record against the repository."""
        kind = record["op"]
        if kind == "ADD_EMP":
            self.repo.drop_employee(record["ident"])
        elif kind == "ADD_TASK":
            self.repo.drop_task(record["ident"])
        elif kind == "BIND":
            self._undo_bind(record)
        elif kind == "PROGRESS":
            self._undo_progress(record)
        elif kind == "DEL_EMP":
            self._restore_employee(record)
        elif kind == "DEL_TASK":
            self._restore_task(record)
        else:
            raise ValueError("unknown undo record")

    def _undo_bind(self, record):
        task = self.repo.task(record["task"])
        employee = self.repo.employee(record["emp"])
        task.owner = None
        task.status = "OPEN"
        task.progress = record["progress"]
        employee.load -= task.effort
        if employee.load < 0:
            employee.load = 0
        employee.tasks -= 1

    def _undo_progress(self, record):
        task = self.repo.task(record["task"])
        if record["freed"] and record["emp"]:
            employee = self.repo.employee(record["emp"])
            employee.load += record["freed"]
        task.progress = record["progress"]
        task.status = record["status"]

    def _restore_employee(self, record):
        employee = Employee(
            record["ident"], record["name"], record["skill"], record["capacity"]
        )
        employee.load = record["load"]
        employee.tasks = record["tasks"]
        self.repo.employees[record["ident"]] = employee

    def _restore_task(self, record):
        task = Task(
            record["ident"],
            record["title"],
            record["skill"],
            record["effort"],
            record["priority"],
        )
        task.owner = record["owner"]
        task.progress = record["progress"]
        task.status = record["status"]
        self.repo.tasks[record["ident"]] = task
        if task.owner and task.status == "COMPLETE":
            owner = self.repo.employee(task.owner)
            owner.tasks += 1
