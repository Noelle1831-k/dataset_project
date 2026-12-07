"""Command router and the stdin -> stdout line-protocol loop."""

import sys

from journal import JournalLog
from lexer import LexError, check_keys, decode_int, decode_label, split_fields, take
from metrics import (format_feed_row, format_filter_header, format_leaderboard_header,
                     format_outlier, format_rank, format_report, report_stats)
from ops import OperationEngine
from registry import Registry
from search import METRICS, filter_feeds, leaderboard

STOP_COMMANDS = ("EXIT", "QUIT")


def decode_metric(fields):
    """Validate the metric field shared by LEADERBOARD and REPORT."""
    metric = take(fields, "metric")
    if metric not in METRICS:
        raise LexError("ERR BAD_ARG", "metric", "field=metric")
    return metric


def optional(fields, key, decoder):
    """Decode a field only when the caller supplied it."""
    if key not in fields:
        return None
    return decoder(fields[key])


def run_filter(registry, fields):
    """Handle the read-only FILTER scan."""
    check_keys(fields, ("zone", "cls", "min_dwell", "max_conf"))
    zone = optional(fields, "zone", lambda v: decode_label(v, "zone"))
    cls = optional(fields, "cls", lambda v: decode_label(v, "cls"))
    min_dwell = optional(fields, "min_dwell", lambda v: decode_int(v, 0, 600000, "min_dwell"))
    max_conf = optional(fields, "max_conf", lambda v: decode_int(v, 0, 10000, "max_conf"))
    rows = filter_feeds(registry, zone, cls, min_dwell, max_conf)
    lines = [format_filter_header(len(rows))]
    for feed, count, dwell, motion in rows:
        lines.append(format_feed_row(feed, count, dwell, motion))
    return lines


def run_leaderboard(registry, fields):
    """Handle the top-K ranking query."""
    check_keys(fields, ("metric", "k", "zone", "cls"))
    metric = decode_metric(fields)
    k = decode_int(take(fields, "k"), 1, 10, "k")
    zone = optional(fields, "zone", lambda v: decode_label(v, "zone"))
    cls = optional(fields, "cls", lambda v: decode_label(v, "cls"))
    rows = leaderboard(registry, metric, k, zone, cls)
    lines = [format_leaderboard_header(metric, len(rows))]
    for position, (cam, value) in enumerate(rows, start=1):
        lines.append(format_rank(position, cam, value))
    return lines


def run_report(registry, fields):
    """Handle the statistical rollup query."""
    check_keys(fields, ("metric", "cls"))
    metric = decode_metric(fields)
    cls = optional(fields, "cls", lambda v: decode_label(v, "cls"))
    stats, rows = report_stats(registry, metric, cls)
    lines = [format_report(metric, stats)]
    for cam, value in rows:
        lines.append(format_outlier(cam, value))
    return lines


def dispatch(cmd, fields, registry, engine):
    """Map one parsed command onto its handler."""
    if cmd == "REGISTER":
        return engine.register(fields)
    if cmd == "INGEST":
        return engine.ingest(fields)
    if cmd == "UPDATE":
        return engine.update(fields)
    if cmd == "REMOVE":
        return engine.remove(fields)
    if cmd == "ROLLBACK":
        return engine.rollback(fields)
    if cmd == "FILTER":
        return run_filter(registry, fields)
    if cmd == "LEADERBOARD":
        return run_leaderboard(registry, fields)
    if cmd == "REPORT":
        return run_report(registry, fields)
    raise LexError("ERR UNKNOWN_CMD", "cmd", "cmd=" + cmd)


def run(stream):
    """Consume lines until EOF/EXIT and return the rendered output lines."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    lines = []
    for raw in stream:
        text = raw.strip()
        if not text:
            continue
        try:
            cmd, fields = split_fields(text)
            if cmd in STOP_COMMANDS:
                break
            lines.extend(dispatch(cmd, fields, registry, engine))
        except LexError as exc:
            lines.append(exc.render())
    return lines


def main():
    rendered = run(sys.stdin)
    if rendered:
        sys.stdout.write("\n".join(rendered) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
