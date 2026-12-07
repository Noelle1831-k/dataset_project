"""Range filtering and listing of ordered progression steps."""

import parser


def visible_bounds(store, low, high):
    """Clamp a requested inclusive window onto the existing rows."""
    limit = high if high < store.count() else store.count() - 1
    if low > limit:
        return None
    return (low, limit)


def format_row(store, index):
    step = store.steps[index]
    return "%d %s %s %s %d %d" % (
        index, step["id"], parser.note_name(step["root"], store.shift),
        step["quality"], step["beats"], step["velocity"])


def list_range(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    low = parser.parse_int(args[0], 0, 63)
    high = parser.parse_int(args[1], 0, 63)
    if low is None or high is None or low > high:
        return ["ERR RANGE"]
    window = visible_bounds(store, low, high)
    rows = []
    if window is not None:
        index = window[0]
        while index <= window[1]:
            rows.append(format_row(store, index))
            index += 1
    return ["LIST %d" % len(rows)] + rows + ["END"]
