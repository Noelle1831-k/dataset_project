"""Integer aggregates and the STAT report formatter."""
from parser import valid_name
from store import find_ds


def trunc_div(num, den):
    """Integer division truncated toward zero, sign handled explicitly."""
    quo = abs(num) // den
    if num < 0:
        return -quo
    return quo


def collect_ints(ds):
    values = []
    nulls = 0
    for row in ds["rows"]:
        for idx, col in enumerate(ds["cols"]):
            raw = row["cells"][idx]
            if raw == "NULL":
                nulls += 1
            elif col["type"] == "int":
                values.append(int(raw))
    return values, nulls


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    pair = ordered[mid - 1] + ordered[mid]
    return trunc_div(pair, 2)


def cmd_stat(store, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    name = args[0]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    values, nulls = collect_ints(ds)
    nrows = len(ds["rows"])
    ncols = len(ds["cols"])
    cells = nrows * ncols
    if values:
        total = sum(values)
        smallest = min(values)
        largest = max(values)
        mean = trunc_div(total, len(values))
        median = median_of(values)
    else:
        total = 0
        smallest = 0
        largest = 0
        mean = 0
        median = 0
    return "OK STAT {} {} {} {} {} {} {} {} {} {} {}".format(
        name, nrows, ncols, cells, nulls, len(values), total, mean, median, smallest, largest
    )
