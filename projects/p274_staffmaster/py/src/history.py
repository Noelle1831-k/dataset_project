"""Undo history: full state snapshots and inverse replay."""
from parser import CommandError
from store import Employee


class History:
    def __init__(self):
        self.snapshots = []
        self.limit = 64

    def make_snapshot(self, state, label):
        employees = [employee.clone() for employee in state.employees]
        return {
            "capacity": state.capacity,
            "budget": state.budget,
            "week": state.week,
            "employees": employees,
            "label": label,
        }

    def push(self, snap):
        self.snapshots.append(snap)
        if len(self.snapshots) > self.limit:
            del self.snapshots[0]
        return len(self.snapshots)

    def capture(self, state, label):
        return self.push(self.make_snapshot(state, label))

    def restore(self, state):
        if not self.snapshots:
            raise CommandError("EMPTY")
        snap = self.snapshots.pop()
        state.capacity = snap["capacity"]
        state.budget = snap["budget"]
        state.week = snap["week"]
        state.ready = True
        state.employees = [employee.clone() for employee in snap["employees"]]
        return snap["label"]

    def reset(self):
        self.snapshots = []
