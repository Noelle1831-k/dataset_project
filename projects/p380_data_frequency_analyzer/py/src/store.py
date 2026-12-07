MAX_SETS = 64


class Dataset:
    def __init__(self, name, cap):
        self.name = name
        self.cap = cap
        self.values = []


class App:
    def __init__(self):
        self.sets = []
        self.hist = []


def find_ds(app, name):
    idx = 0
    while idx < len(app.sets):
        if app.sets[idx].name == name:
            return idx
        idx += 1
    return -1


def create_ds(app, name, cap):
    if len(app.sets) >= MAX_SETS:
        return -1
    ds = Dataset(name, cap)
    app.sets.append(ds)
    return len(app.sets) - 1


def remove_ds(app, index):
    if index < 0 or index >= len(app.sets):
        return None
    ds = app.sets.pop(index)
    return ds


def insert_at(ds, index, value):
    n = len(ds.values)
    if index < 0 or index > n:
        return False
    ds.values.append(value)
    i = n
    while i > index:
        ds.values[i] = ds.values[i - 1]
        i -= 1
    ds.values[index] = value
    return True


def remove_at(ds, index):
    n = len(ds.values)
    if index < 0 or index >= n:
        return None
    old = ds.values[index]
    i = index
    while i < n - 1:
        ds.values[i] = ds.values[i + 1]
        i += 1
    ds.values.pop()
    return old


def set_at(ds, index, value):
    if index < 0 or index >= len(ds.values):
        return None
    old = ds.values[index]
    ds.values[index] = value
    return old
