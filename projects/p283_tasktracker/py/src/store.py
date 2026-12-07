from dataclasses import dataclass


@dataclass
class Task:
    task_id: str
    title: str
    priority: int
    duration: int
    deadline: int
    progress: int = 0

    def clone(self):
        return Task(self.task_id, self.title, self.priority,
                    self.duration, self.deadline, self.progress)

    def status(self):
        if self.progress <= 0:
            return "PENDING"
        if self.progress >= 100:
            return "DONE"
        return "ACTIVE"


class Store:
    def __init__(self):
        self.tasks = {}

    def get(self, task_id):
        return self.tasks.get(task_id)

    def exists(self, task_id):
        return task_id in self.tasks

    def insert(self, task):
        self.tasks[task.task_id] = task

    def remove(self, task_id):
        return self.tasks.pop(task_id, None)

    def ordered(self):
        result = []
        for key in sorted(self.tasks.keys()):
            result.append(self.tasks[key])
        return result

    def count(self):
        total = 0
        for _ in self.tasks:
            total += 1
        return total
