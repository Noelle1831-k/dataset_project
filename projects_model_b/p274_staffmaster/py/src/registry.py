"""Indexed employee repository with cloneable snapshot support."""


class Registry:
    def __init__(self):
        self._items = {}

    def add(self, employee):
        if employee.eid in self._items:
            return False
        self._items[employee.eid] = employee
        return True

    def get(self, eid):
        return self._items.get(eid)

    def contains(self, eid):
        return eid in self._items

    def remove(self, eid):
        if eid not in self._items:
            return None
        return self._items.pop(eid)

    def count(self):
        return len(self._items)

    def all(self):
        return [self._items[key] for key in sorted(self._items)]

    def clone(self):
        copy = Registry()
        for item in self._items.values():
            copy.add(item.clone())
        return copy

    def role_count(self, role):
        total = 0
        for item in self._items.values():
            if item.role == role:
                total += 1
        return total

    def payroll(self):
        total = 0
        for item in self._items.values():
            total += item.salary
        return total

    def aggregate(self):
        """Snapshot of scalar repository counters."""
        star = 0
        risky = 0
        for item in self._items.values():
            if item.status() == "STAR":
                star += 1
            if item.status() == "AT_RISK":
                risky += 1
        return {"count": self.count(), "payroll": self.payroll(), "star": star, "risky": risky}
