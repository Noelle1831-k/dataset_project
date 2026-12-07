"""In-memory request container and employee balance ledger."""

MAX_REQ = 1024
MAX_EMP = 256
DEFAULT_LIMIT = 30


class Request:
    """One vacation request row."""

    def __init__(self, rid, emp, days, start, kind, priority):
        self.id = rid
        self.emp = emp
        self.days = days
        self.start = start
        self.kind = kind
        self.status = "PENDING"
        self.priority = priority

    def end_day(self):
        return self.start + self.days - 1

    def snapshot(self):
        row = Request(self.id, self.emp, self.days, self.start, self.kind, self.priority)
        row.status = self.status
        return row


class Employee:
    """Ledger row: allowance limit plus approved day usage."""

    def __init__(self, emp, limit):
        self.emp = emp
        self.limit = limit
        self.used = 0

    def available(self):
        rest = self.limit - self.used
        if rest < 0:
            return 0
        return rest


class Store:
    """Flat store with sequential ids and a per-employee ledger."""

    def __init__(self):
        self.requests = []
        self.employees = []
        self.next_id = 1

    def clear(self):
        self.requests = []
        self.employees = []
        self.next_id = 1

    def find_req(self, rid):
        for row in self.requests:
            if row.id == rid:
                return row
        return None

    def find_emp(self, emp):
        for row in self.employees:
            if row.emp == emp:
                return row
        return None

    def ensure_emp(self, emp):
        row = self.find_emp(emp)
        if row is not None:
            return row
        if len(self.employees) >= MAX_EMP:
            return None
        row = Employee(emp, DEFAULT_LIMIT)
        self.employees.append(row)
        return row

    def insert_req(self, row):
        if len(self.requests) >= MAX_REQ:
            return False
        self.requests.append(row)
        self.requests.sort(key=lambda item: item.id)
        return True

    def remove_req(self, rid):
        for idx, row in enumerate(self.requests):
            if row.id == rid:
                del self.requests[idx]
                return row
        return None

    def count_status(self, status):
        total = 0
        for row in self.requests:
            if row.status == status:
                total += 1
        return total

    def distinct_employees(self):
        names = []
        for row in self.requests:
            if row.emp not in names:
                names.append(row.emp)
        return names
