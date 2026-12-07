"""Data set containers, row indexing and whole-store snapshots."""


class Dataset:
    def __init__(self, name, cols):
        self.name = name
        self.cols = cols
        self.rows = {}


class Store:
    def __init__(self):
        self.sets = {}
        self.seq = 0

    def next_seq(self):
        self.seq += 1
        return self.seq


def new_store():
    return Store()


def get_set(store, name):
    return store.sets.get(name)


def create_set(store, name, cols):
    ds = Dataset(name, cols)
    store.sets[name] = ds
    return ds


def set_names(store):
    return sorted(store.sets.keys())


def get_row(ds, row_id):
    return ds.rows.get(row_id)


def add_row(ds, row_id, values):
    ds.rows[row_id] = list(values)


def set_cell(ds, row_id, col, val):
    ds.rows[row_id][col - 1] = val


def del_row(ds, row_id):
    if row_id in ds.rows:
        del ds.rows[row_id]
        return True
    return False


def row_ids(ds):
    return sorted(ds.rows.keys())


def row_count(ds):
    return len(ds.rows)


def col_names(ds):
    return ["c" + str(i) for i in range(1, ds.cols + 1)]


def clone_store(store):
    copy = Store()
    copy.seq = store.seq
    for name, ds in store.sets.items():
        dup = Dataset(ds.name, ds.cols)
        for rid, vals in ds.rows.items():
            dup.rows[rid] = list(vals)
        copy.sets[name] = dup
    return copy
