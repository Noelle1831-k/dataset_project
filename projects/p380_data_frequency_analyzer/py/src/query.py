def lower_bound(arr, target):
    low = 0
    high = len(arr)
    while low < high:
        mid = (low + high) // 2
        if arr[mid] < target:
            low = mid + 1
        else:
            high = mid
    return low


def upper_bound(arr, target):
    low = 0
    high = len(arr)
    while low < high:
        mid = (low + high) // 2
        if arr[mid] <= target:
            low = mid + 1
        else:
            high = mid
    return low


def freq_table(ds, low, high):
    ordered = list(ds.values)
    ordered.sort()
    begin = 0 if low is None else lower_bound(ordered, low)
    end = len(ordered) if high is None else upper_bound(ordered, high)
    table = []
    i = begin
    while i < end:
        value = ordered[i]
        count = 0
        while i < end and ordered[i] == value:
            count += 1
            i += 1
        table.append((value, count))
    matched = end - begin
    return table, matched


def find_first(ds, value):
    i = 0
    while i < len(ds.values):
        if ds.values[i] == value:
            return i
        i += 1
    return -1


def count_distinct(ds):
    if len(ds.values) == 0:
        return 0
    ordered = sorted(ds.values)
    total = 1
    i = 1
    while i < len(ordered):
        if ordered[i] != ordered[i - 1]:
            total += 1
        i += 1
    return total


def list_datasets(app):
    names = []
    for ds in app.sets:
        names.append(ds.name)
    return names
