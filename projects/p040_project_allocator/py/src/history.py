"""Undo stack and inverse state replay."""

from store import STATUS_ACTIVE, STATUS_PENDING


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record_add_member(self, ident):
        self.entries.append({"kind": "ADD_MEMBER", "id": ident})

    def record_add_task(self, ident):
        self.entries.append({"kind": "ADD_TASK", "id": ident})

    def record_assign(self, task_id, member_id):
        self.entries.append({"kind": "ASSIGN", "task": task_id, "member": member_id})

    def record_start(self, task_id, member_id, cost, day):
        self.entries.append({
            "kind": "START",
            "task": task_id,
            "member": member_id,
            "cost": cost,
            "day": day,
        })

    def record_complete(self, task_id, member_id):
        self.entries.append({"kind": "COMPLETE", "task": task_id, "member": member_id})

    def depth(self):
        return len(self.entries)

    def undo(self, store):
        if len(self.entries) == 0:
            return "HISTORY"
        entry = self.entries.pop()
        kind = entry["kind"]
        if kind == "ADD_MEMBER":
            store.drop_member(entry["id"])
        elif kind == "ADD_TASK":
            store.drop_task(entry["id"])
        elif kind == "ASSIGN":
            task = store.tasks.get(entry["task"])
            member = store.members.get(entry["member"])
            if task is not None:
                task.member = None
            if member is not None:
                member.busy = False
                member.task = None
        elif kind == "START":
            task = store.tasks.get(entry["task"])
            if task is not None:
                task.status = STATUS_PENDING
                task.cost = 0
            store.spent -= entry["cost"]
            store.day -= entry["day"]
        elif kind == "COMPLETE":
            task = store.tasks.get(entry["task"])
            member = store.members.get(entry["member"])
            if task is not None:
                task.status = STATUS_ACTIVE
            if member is not None:
                member.busy = True
                member.task = entry["task"]
                member.completed -= 1
        return None
