"""Integer aggregate statistics and canonical report formatting."""

from query import color_histogram, covered_total, used_tile_count


def summarize(canvas):
    """Compute exact integer descriptors of the current visible mosaic."""
    cells = canvas.width * canvas.height
    covered = covered_total(canvas)
    coverage_bp = (10000 * covered) // cells if cells > 0 else 0
    histogram = color_histogram(canvas)
    total_color = 0
    for color, count in histogram.items():
        total_color += color * count
    mean_color = total_color // covered if covered > 0 else 0
    ordered_colors = []
    for color in sorted(histogram.keys()):
        ordered_colors.extend([color] * histogram[color])
    median_color = ordered_colors[(covered - 1) // 2] if covered > 0 else 0
    dominant_color = 0
    dominant_count = -1
    for color in sorted(histogram.keys()):
        count = histogram[color]
        if count > dominant_count:
            dominant_count = count
            dominant_color = color
    return {
        "cells": cells,
        "covered": covered,
        "coverage_bp": coverage_bp,
        "tiles": used_tile_count(canvas),
        "mean_color": mean_color,
        "median_color": median_color,
        "dominant_color": dominant_color,
        "style": canvas.style,
    }


def command_stats(state, args):
    """Validate arity and return a single deterministic STATS record."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if args:
        return ["ERR SYNTAX"]
    data = summarize(state.canvas)
    return ["OK STATS cells=%d covered=%d coverage_bp=%d tiles=%d mean_color=%d median_color=%d dominant_color=%d style=%d" % (
        data["cells"], data["covered"], data["coverage_bp"], data["tiles"],
        data["mean_color"], data["median_color"], data["dominant_color"], data["style"])]
