"""Branching command router and stdin-to-stdout protocol loop."""

import sys

from domain import STATUSES, DomainError, check_freq
from journal import JournalLog
from lexer import (LexError, parse_int, reject_unknown, require, split_pairs,
                   tokenize)
from metrics import render_inspect, render_job, render_rank, render_report
from ops import OperationEngine
from registry import Registry
from search import filter_jobs, leaderboard

REGISTER_KEYS = ("id", "src", "dest", "freq", "size", "priority")
FILTER_KEYS = ("freq", "dest", "status", "min_size", "max_size")


def decode_bounds(pairs):
    """Type-check the optional FILTER predicates."""
    bounds = {}
    for key in ("freq", "dest", "status"):
        if key in pairs:
            bounds[key] = pairs[key]
    if "freq" in bounds:
        bounds["freq"] = check_freq(bounds["freq"])
    if "status" in bounds and bounds["status"] not in STATUSES:
        raise LexError("BAD_STATUS")
    if "min_size" in pairs:
        bounds["min_size"] = parse_int(pairs["min_size"], 0, 1000000, "BAD_SIZE")
    if "max_size" in pairs:
        bounds["max_size"] = parse_int(pairs["max_size"], 0, 1000000, "BAD_SIZE")
    if "min_size" in bounds and "max_size" in bounds:
        if bounds["min_size"] > bounds["max_size"]:
            raise LexError("BAD_SIZE")
    return bounds


def dispatch(tokens, context):
    """Return (output_lines, stop_flag) for a single decoded command."""
    verb = tokens[0].upper()
    pairs = split_pairs(tokens[1:])
    engine = context["engine"]

    if verb in ("EXIT", "QUIT"):
        reject_unknown(pairs, ())
        return [], True
    if verb == "REGISTER":
        require(pairs, REGISTER_KEYS)
        reject_unknown(pairs, REGISTER_KEYS)
        return engine.register(pairs), False
    if verb == "UPDATE":
        require(pairs, ("id", "field", "value"))
        reject_unknown(pairs, ("id", "field", "value"))
        return engine.update(pairs), False
    if verb == "REMOVE":
        require(pairs, ("id",))
        reject_unknown(pairs, ("id",))
        return engine.remove(pairs), False
    if verb == "RUN":
        require(pairs, ("id", "result", "bytes"))
        reject_unknown(pairs, ("id", "result", "bytes"))
        return engine.run(pairs), False
    if verb == "ROLLBACK":
        require(pairs, ("steps",))
        reject_unknown(pairs, ("steps",))
        return engine.rollback(pairs), False
    if verb == "FILTER":
        reject_unknown(pairs, FILTER_KEYS)
        bounds = decode_bounds(pairs)
        rows = filter_jobs(context["registry"], bounds)
        lines = ["FILTER count=%d" % len(rows)]
        for job in rows:
            lines.append(render_job(job))
        return lines, False
    if verb == "LEADERBOARD":
        require(pairs, ("top",))
        reject_unknown(pairs, ("top",))
        top = parse_int(pairs["top"], 1, 50, "BAD_TOP")
        rows = leaderboard(context["registry"], top)
        lines = ["LEADERBOARD top=%d" % top]
        for position, job in enumerate(rows, start=1):
            lines.append(render_rank(position, job))
        return lines, False
    if verb == "REPORT":
        reject_unknown(pairs, ())
        return render_report(context["registry"], context["journal"]), False
    if verb == "INSPECT":
        require(pairs, ("id",))
        reject_unknown(pairs, ("id",))
        job = context["registry"].get(pairs["id"])
        if job is None:
            raise LexError("NOT_FOUND")
        return [render_inspect(job)], False
    raise LexError("UNKNOWN_CMD")


def run_lines(lines, context):
    """Drive the protocol until EXIT/QUIT, printing one line per emission."""
    for raw in lines:
        text = raw.strip()
        if not text:
            continue
        try:
            tokens = tokenize(text)
            output, stop = dispatch(tokens, context)
        except (LexError, DomainError) as err:
            print("ERR %s" % err.code)
            continue
        for line in output:
            print(line)
        if stop:
            break
    return 0


def build_context():
    """Wire registry, journal and operation engine once per process."""
    registry = Registry()
    journal = JournalLog()
    return {"registry": registry, "journal": journal,
            "engine": OperationEngine(registry, journal)}


def main(argv):
    """Read stdin as a command stream; arguments are intentionally ignored."""
    context = build_context()
    return run_lines(sys.stdin, context)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
