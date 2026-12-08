class Registry:
    """Indexed suite repository with aggregate counters."""

    def __init__(self):
        self.rows = {}

    def add(self, suite):
        self.rows[suite.sid] = suite

    def get(self, sid):
        return self.rows.get(sid)

    def has(self, sid):
        return sid in self.rows

    def remove(self, sid):
        return self.rows.pop(sid, None)

    def all_rows(self):
        return list(self.rows.values())

    def count(self):
        return len(self.rows)

    def total_cases(self):
        return sum(row.cases for row in self.rows.values())

    def snapshot(self):
        return [row.clone() for row in self.rows.values()]

    def restore(self, rows):
        self.rows = {row.sid: row.clone() for row in rows}
