"""Record containers and indexed state for the predictor."""

CAPACITY = 10000


class Row:
    """One observed data point."""

    __slots__ = ("id", "x1", "x2", "y")

    def __init__(self, record_id, x1, x2, y):
        self.id = record_id
        self.x1 = x1
        self.x2 = x2
        self.y = y


def clone_row(row):
    """Create an independent copy for history replay."""
    return Row(row.id, row.x1, row.x2, row.y)


class Store:
    """Append-ordered rows with a constant-time id index."""

    def __init__(self):
        self.rows = []
        self.index = {}

    def size(self):
        return len(self.rows)

    def find(self, record_id):
        return self.index.get(record_id)

    def add(self, row):
        if row.id in self.index:
            return False
        if len(self.rows) >= CAPACITY:
            return False
        self.index[row.id] = row
        self.rows.append(row)
        return True

    def remove(self, record_id):
        row = self.index.pop(record_id, None)
        if row is None:
            return None
        for pos in range(len(self.rows)):
            if self.rows[pos].id == record_id:
                del self.rows[pos]
                break
        return row

    def replace(self, row):
        old = self.index.get(row.id)
        if old is None:
            return False
        for pos in range(len(self.rows)):
            if self.rows[pos].id == row.id:
                self.rows[pos] = row
                break
        self.index[row.id] = row
        return True

    def all_rows(self):
        return list(self.rows)


def make_store():
    return Store()
