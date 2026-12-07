"""Filtering and range scans over coverage records."""

from parser import expect_args
from store import (parse_bounded, parse_module, module_ids, record_bp)


def handle_list(store, args):
    if not expect_args(args, 3, 3):
        return ["ERR SYNTAX"]
    module = parse_module(args, 0)
    if module is None:
        return ["ERR ARG"]
    min_bp = parse_bounded(args[1], 0, 10000)
    max_bp = parse_bounded(args[2], 0, 10000)
    if min_bp < 0 or max_bp < 0:
        return ["ERR ARG"]
    if min_bp > max_bp:
        return ["ERR DOMAIN"]
    ids = module_ids(store, module)
    rows = []
    for file_id in ids:
        rec = store.find(file_id)
        if rec is None:
            continue
        bp = record_bp(rec)
        if bp < min_bp or bp > max_bp:
            continue
        rows.append(file_id + " " + rec.module + " " + str(rec.total) + " " + str(rec.covered) + " " + str(bp))
    lines = ["LIST " + str(len(rows))]
    for row in rows:
        lines.append(row)
    return lines
