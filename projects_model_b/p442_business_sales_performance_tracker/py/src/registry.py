"""Indexed in-memory repository for sales records and representative goals."""
from domain import Sale


class Registry:
    """Holds records by normalized id plus goal targets by representative."""
    def __init__(self):
        self.records = {}
        self.goals = {}

    def exists(self, ident):
        return ident in self.records

    def get(self, ident):
        return self.records.get(ident)

    def add(self, sale):
        self.records[sale.ident] = sale

    def replace(self, sale):
        self.records[sale.ident] = sale

    def remove(self, ident):
        return self.records.pop(ident, None)

    def goal_for(self, rep):
        return self.goals.get(rep)

    def set_goal(self, rep, target):
        self.goals[rep] = target

    def for_rep(self, rep):
        return [sale for sale in self.records.values() if sale.rep == rep]

    def all_records(self):
        return list(self.records.values())

    def snapshot(self):
        """Capture the complete state before a mutation."""
        return (dict(self.records), dict(self.goals))

    def restore(self, snapshot):
        records, goals = snapshot
        self.records = dict(records)
        self.goals = dict(goals)

    def totals(self):
        """Return aggregate record/open/closed counters."""
        total = len(self.records)
        closed = sum(1 for sale in self.records.values() if sale.status == "CLOSED")
        return total, total - closed, closed
