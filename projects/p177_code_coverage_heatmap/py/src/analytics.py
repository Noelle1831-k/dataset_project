"""Aggregate coverage statistics and heatmap band rendering."""

from parser import expect_args
from store import (parse_module, module_ids, record_bp, band_for, coverage_bp)


LOW_THRESHOLD = 5000


def collect_bp(store, module):
    ids = module_ids(store, module)
    values = []
    total = 0
    covered = 0
    for file_id in ids:
        rec = store.find(file_id)
        if rec is None:
            continue
        values.append(record_bp(rec))
        total += rec.total
        covered += rec.covered
    values.sort()
    return values, total, covered


def handle_stats(store, args):
    if not expect_args(args, 0, 1):
        return ["ERR SYNTAX"]
    module = parse_module(args, 0)
    if module is None:
        return ["ERR ARG"]
    values, total, covered = collect_bp(store, module)
    count = len(values)
    mean_bp = 0
    median_bp = 0
    min_bp = 0
    max_bp = 0
    low = 0
    if count > 0:
        mean_bp = sum(values) // count
        min_bp = values[0]
        max_bp = values[count - 1]
        middle = count // 2
        if count % 2 == 1:
            median_bp = values[middle]
        else:
            median_bp = (values[middle - 1] + values[middle]) // 2
        for value in values:
            if value < LOW_THRESHOLD:
                low += 1
    text = "STATS files=" + str(count) + " total=" + str(total)
    text += " covered=" + str(covered) + " mean_bp=" + str(mean_bp)
    text += " median_bp=" + str(median_bp) + " min_bp=" + str(min_bp)
    text += " max_bp=" + str(max_bp) + " low=" + str(low)
    return [text]


def handle_heat(store, args):
    if not expect_args(args, 0, 1):
        return ["ERR SYNTAX"]
    module = parse_module(args, 0)
    if module is None:
        return ["ERR ARG"]
    ids = module_ids(store, module)
    lines = ["HEAT " + str(len(ids))]
    for file_id in ids:
        rec = store.find(file_id)
        if rec is None:
            continue
        bp = record_bp(rec)
        lines.append(file_id + " " + band_for(bp) + " " + str(bp))
    return lines
