"""Command router and stdin-to-stdout session loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from lexer import (LexError, decode_group, decode_id, decode_int, decode_method,
                   decode_name, optional_int, reject_unknown, require, tokenize)
from metrics import (MetricsError, correlate_basis, format_correlation,
                     format_report, render_rankings)
from ops import OpsError, OperationEngine
from registry import Repository
from search import SearchError, rank_candidates
from journal import create_journal


def _register(args, engine):
    reject_unknown(args, {"id", "name", "group"})
    ident = decode_id(require(args, "id"))
    name = decode_name(require(args, "name"))
    group = decode_group(args.get("group", "X"))
    return [engine.register(ident, name, group)]


def _append(args, engine):
    reject_unknown(args, {"id", "value"})
    ident = decode_id(require(args, "id"))
    value = decode_int(require(args, "value"), -1000, 1000)
    return [engine.append(ident, value)]


def _update(args, engine):
    reject_unknown(args, {"id", "index", "value"})
    ident = decode_id(require(args, "id"))
    index = decode_int(require(args, "index"), 0, 63)
    value = decode_int(require(args, "value"), -1000, 1000)
    return [engine.update(ident, index, value)]


def _remove(args, engine):
    reject_unknown(args, {"id"})
    return [engine.remove(decode_id(require(args, "id")))]


def _rollback(args, engine):
    reject_unknown(args, {"steps"})
    steps = optional_int(args, "steps", 1, 1, 8)
    return [engine.rollback(steps)]


def _correlate(args, engine):
    reject_unknown(args, {"a", "b", "method"})
    left = engine.repository.get(decode_id(require(args, "a")))
    right = engine.repository.get(decode_id(require(args, "b")))
    method = decode_method(require(args, "method"))
    if left is None or right is None:
        raise OpsError("NOT_FOUND", "unknown correlation operand")
    if left.ident == right.ident:
        raise OpsError("SELF", "correlation requires distinct series")
    coeff = correlate_basis(left.samples, right.samples, method)
    return [format_correlation(left, right, method, coeff)]


def _rank(args, engine):
    reject_unknown(args, {"anchor", "method", "top", "group"})
    anchor = engine.repository.get(decode_id(require(args, "anchor")))
    method = decode_method(require(args, "method"))
    top = decode_int(require(args, "top"), 1, 10)
    group = decode_group(args["group"]) if "group" in args else None
    if anchor is None:
        raise OpsError("NOT_FOUND", "unknown anchor")
    rows = rank_candidates(engine.repository, anchor, method, top, group)
    return render_rankings(anchor, method, rows)


def _report(args, engine):
    reject_unknown(args, {"id"})
    series = engine.repository.get(decode_id(require(args, "id")))
    if series is None:
        raise OpsError("NOT_FOUND", "unknown report id")
    return [format_report(series)]


def dispatch(command, args, engine):
    """Route one parsed command to its domain handler."""
    if command == "REGISTER":
        return _register(args, engine)
    if command == "APPEND":
        return _append(args, engine)
    if command == "UPDATE":
        return _update(args, engine)
    if command == "REMOVE":
        return _remove(args, engine)
    if command == "ROLLBACK":
        return _rollback(args, engine)
    if command == "CORRELATE":
        return _correlate(args, engine)
    if command == "RANK":
        return _rank(args, engine)
    if command == "REPORT":
        return _report(args, engine)
    raise LexError("CMD", "unknown command")


def run_session(stream=None, out=None):
    """Run a deterministic line-protocol session until EOF or EXIT."""
    stream = sys.stdin if stream is None else stream
    out = sys.stdout if out is None else out
    repository = Repository()
    engine = OperationEngine(repository, create_journal())
    for raw_line in stream:
        if not raw_line.strip():
            continue
        try:
            command, args = tokenize(raw_line)
            if command in ("EXIT", "QUIT"):
                break
            lines = dispatch(command, args, engine)
            for line in lines:
                print(line, file=out)
        except (LexError, OpsError, MetricsError, SearchError) as exc:
            print("ERR " + exc.code, file=out)
    return 0


if __name__ == "__main__":
    raise SystemExit(run_session())
