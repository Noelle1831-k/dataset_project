"""Predicate filtering, comparison alignment and deterministic sorting."""
from domain import encode_row, ordered_ids
from lexer import DecodeError, parse_int, parse_uint, valid_id

FILTER_OPS = ("LT", "LE", "EQ", "NE", "GE", "GT")


def evaluate(value, op, wanted):
    """Evaluate one integer predicate without reflection."""
    if op == "LT":
        return value < wanted
    if op == "LE":
        return value <= wanted
    if op == "EQ":
        return value == wanted
    if op == "NE":
        return value != wanted
    if op == "GE":
        return value >= wanted
    return value > wanted


def filter_rows(dataset, column, op, wanted):
    """Return matching row ids in canonical order."""
    index = column - 1
    matches = []
    for row_id in ordered_ids(dataset):
        if evaluate(dataset.rows[row_id][index], op, wanted):
            matches.append(row_id)
    return matches


def filter_command(tokens, registry):
    if len(tokens) != 5:
        return ["ERR ARGS"]
    if not valid_id(tokens[1]):
        return ["ERR ID"]
    dataset = registry.get(tokens[1])
    if dataset is None:
        return ["ERR NO_DATASET"]
    try:
        column = parse_uint(tokens[2], 1, dataset.ncols)
        wanted = parse_int(tokens[4], -1000000000, 1000000000)
    except DecodeError as exc:
        return [f"ERR {exc.code}"]
    op = tokens[3].upper()
    if op not in FILTER_OPS:
        return ["ERR OP"]
    matches = filter_rows(dataset, column, op, wanted)
    lines = [f"FILTER {dataset.ident} col={column} matches={len(matches)}"]
    for row_id in matches:
        lines.append(f"ROW {row_id} {encode_row(dataset.rows[row_id])}")
    return lines


def compare_datasets(left, right):
    """Align keys and compute exact integer cell deltas."""
    common = sorted(set(left.rows).intersection(right.rows))
    only_left = len(left.rows) - len(common)
    only_right = len(right.rows) - len(common)
    total = 0
    columns = []
    for index in range(left.ncols):
        diffs = 0
        max_delta = 0
        for row_id in common:
            delta = abs(left.rows[row_id][index] - right.rows[row_id][index])
            if delta != 0:
                diffs += 1
            if delta > max_delta:
                max_delta = delta
        total += diffs
        columns.append((diffs, max_delta))
    lines = [f"CMP {left.ident} {right.ident} cols={left.ncols} common={len(common)} "
             f"only_left={only_left} only_right={only_right} diffs={total}"]
    for offset, (diffs, max_delta) in enumerate(columns, 1):
        lines.append(f"COL {offset} diffs={diffs} maxdelta={max_delta}")
    return lines


def compare_command(tokens, registry):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    if not valid_id(tokens[1]) or not valid_id(tokens[2]):
        return ["ERR ID"]
    left = registry.get(tokens[1])
    right = registry.get(tokens[2])
    if left is None or right is None:
        return ["ERR NO_DATASET"]
    if left.ncols != right.ncols:
        return ["ERR SHAPE"]
    return compare_datasets(left, right)
