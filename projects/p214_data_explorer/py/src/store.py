"""Entity containers for datasets: tables, rows and indexed lookup."""

MAX_TABLES = 64


class Table:
    def __init__(self, name, cols):
        self.name = name
        self.cols = list(cols)
        self.rows = {}

    def col_index(self, col):
        idx = 0
        for name in self.cols:
            if name == col:
                return idx
            idx += 1
        return -1

    def row_ids(self):
        return sorted(self.rows.keys())

    def add_row(self, rid, values):
        self.rows[rid] = list(values)

    def row_count(self):
        return len(self.rows)


class Store:
    def __init__(self):
        self.tables = {}

    def table(self, name):
        return self.tables.get(name)

    def add_table(self, table):
        self.tables[table.name] = table

    def remove_table(self, name):
        self.tables.pop(name, None)

    def table_names(self):
        return sorted(self.tables.keys())

    def clone(self):
        copy = Store()
        for name in self.tables:
            src = self.tables[name]
            dst = Table(src.name, src.cols)
            for rid in src.rows:
                dst.rows[rid] = list(src.rows[rid])
            copy.tables[name] = dst
        return copy

    def restore(self, other):
        self.tables = {}
        for name in other.tables:
            src = other.tables[name]
            dst = Table(src.name, src.cols)
            for rid in src.rows:
                dst.rows[rid] = list(src.rows[rid])
            self.tables[name] = dst

    def total_rows(self):
        total = 0
        for name in self.tables:
            total += self.tables[name].row_count()
        return total
