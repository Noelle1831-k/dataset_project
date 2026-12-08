"""Statistical rollups and canonical line formatters."""
import domain


def percentile(values, pct):
    """Nearest-rank percentile over an ascending list."""
    n = len(values)
    if n == 0:
        return 0
    return values[((n - 1) * pct) // 100]


def median(values):
    n = len(values)
    if n == 0:
        return 0
    if n % 2 == 1:
        return values[n // 2]
    return (values[n // 2 - 1] + values[n // 2]) // 2


def collect_stats(registry, mosaic):
    """Gather per-cell deltas, total fit and filled count."""
    deltas = []
    fit_total = 0
    for index in range(mosaic.count()):
        tid = mosaic.cells[index]
        if tid is None:
            continue
        tile = registry.tile(tid)
        target = domain.cell_target(mosaic.cols, mosaic.rows, index)
        deltas.append(domain.delta_rgb(target, tile.rgb()))
        fit_total += domain.fit_bp(mosaic.mode, target, tile.rgb())
    deltas.sort()
    filled = len(deltas)
    return deltas, fit_total, filled


def compute_report(registry, mosaic):
    """Build the numeric report record for one mosaic."""
    deltas, fit_total, filled = collect_stats(registry, mosaic)
    cells = mosaic.count()
    coverage = filled * 10000 // cells
    if filled == 0:
        mean = 0
        avg_fit = 0
    else:
        total = 0
        for value in deltas:
            total += value
        mean = total // filled
        avg_fit = fit_total // filled
    score = avg_fit * coverage // 10000
    return {
        "mid": mosaic.mid,
        "cells": cells,
        "filled": filled,
        "coverage": coverage,
        "mode": domain.MODE_NAMES[mosaic.mode],
        "mean": mean,
        "p50": median(deltas),
        "p90": percentile(deltas, 90),
        "score": score,
    }


def format_report(report):
    """Render the single canonical REPORT line."""
    return ("REPORT mid=%s cells=%d filled=%d coverage_bp=%d mode=%s "
            "mean_delta=%d p50_delta=%d p90_delta=%d score=%d"
            % (report["mid"], report["cells"], report["filled"],
               report["coverage"], report["mode"], report["mean"],
               report["p50"], report["p90"], report["score"]))


def format_filter(hits, total_tiles):
    """Render the FILTER header plus one line per ranked tile."""
    lines = ["OK FILTER count=%d tiles=%d" % (len(hits), total_tiles)]
    for dist, tid, stock in hits:
        lines.append("TILE tid=%s dist=%d stock=%d" % (tid, dist, stock))
    return lines
