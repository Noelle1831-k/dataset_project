"""Deterministic multi-key ranking with stable identifier tie-breaking."""

import analytics
import parser
import store

METRICS = ("mean", "range", "checksum", "median")


def metric_value(image, metric):
    metrics = analytics.grid_metrics(image["grid"])
    if metric == "range":
        return metrics["max"] - metrics["min"]
    if metric == "checksum":
        return metrics["checksum"]
    if metric == "median":
        return metrics["median"]
    return metrics["mean"]


def rank_images(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    metric = tokens[1]
    if metric not in METRICS:
        return "ERR ARG"
    limit = parser.parse_int(tokens[2])
    if limit is None:
        return "ERR ARG"
    if not parser.in_range(limit, 1, 1000):
        return "ERR DOMAIN"
    rows = []
    for image_id, image in state["images"].items():
        rows.append((image_id, metric_value(image, metric)))
    rows.sort(key=lambda pair: (-pair[1], pair[0]))
    shown = min(limit, len(rows))
    lines = ["RANK %s %d" % (metric, shown)]
    index = 0
    while index < shown:
        image_id, value = rows[index]
        lines.append("%d %s %d" % (index + 1, image_id, value))
        index += 1
    return "\n".join(lines)
