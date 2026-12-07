"""Aggregate statistics, coverage basis points and report formatting."""

from history import history_depth
from store import covered_count, target_count


def compute_stats(engine):
    total = len(engine.pieces)
    placed = 0
    kind_counts = {"S": 0, "T": 0, "C": 0}
    cell_sum = 0
    for piece_id in engine.order:
        piece = engine.pieces[piece_id]
        kind_counts[piece["kind"]] += 1
        cell_sum += len(piece["cells"])
        if piece["placed"]:
            placed += 1
    target = target_count(engine)
    covered = covered_count(engine)
    if target > 0:
        coverage = covered * 10000 // target
    else:
        coverage = 0
    if total > 0:
        mean_cells = cell_sum // total
    else:
        mean_cells = 0
    return {
        "pieces": total,
        "placed": placed,
        "remaining": total - placed,
        "target": target,
        "covered": covered,
        "coverage": coverage,
        "history": history_depth(engine),
        "S": kind_counts["S"],
        "T": kind_counts["T"],
        "C": kind_counts["C"],
        "mean_cells": mean_cells,
    }


def format_stats(stats):
    text = "STATS pieces=%d placed=%d remaining=%d target=%d covered=%d" % (
        stats["pieces"], stats["placed"], stats["remaining"],
        stats["target"], stats["covered"])
    text += " coverage=%d history=%d S=%d T=%d C=%d mean_cells=%d" % (
        stats["coverage"], stats["history"], stats["S"],
        stats["T"], stats["C"], stats["mean_cells"])
    return text
