"""Lowest-coverage ranking with deterministic tie-breaking."""

from parser import expect_args
from store import (parse_positive, parse_module, module_ids, record_bp)


def rank_rows(store, module, limit):
    ids = module_ids(store, module)
    rows = []
    for file_id in ids:
        rec = store.find(file_id)
        if rec is None:
            continue
        rows.append((record_bp(rec), file_id, rec.module))
    rows.sort(key=lambda item: (item[0], item[1]))
    selected = []
    index = 0
    while index < len(rows) and index < limit:
        bp, file_id, mod = rows[index]
        selected.append((index + 1, bp, file_id, mod))
        index += 1
    return selected


def handle_rank(store, args):
    if not expect_args(args, 1, 2):
        return ["ERR SYNTAX"]
    limit = parse_positive(args[0])
    if limit < 0:
        return ["ERR ARG"]
    module = parse_module(args, 1)
    if module is None:
        return ["ERR ARG"]
    rows = rank_rows(store, module, limit)
    lines = ["RANK " + str(len(rows))]
    for pos, bp, file_id, mod in rows:
        lines.append(str(pos) + " " + file_id + " " + mod + " " + str(bp))
    return lines
