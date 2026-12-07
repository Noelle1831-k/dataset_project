"""Command router and stdin-to-stdout protocol loop."""

import sys

from lexer import InputError, decode_id, ensure_known, parse_args, require, tokenize
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import parse_filter, parse_leaderboard, filter_records, rank_records
from metrics import compute_metrics, format_summary, format_threat


def route(command, tokens, operations, registry):
    """Dispatch one non-empty command line and return its output lines."""
    if command == "REGISTER":
        return [operations.register(tokens)]
    if command == "UPDATE":
        return [operations.update(tokens)]
    if command == "REMOVE":
        return [operations.remove(tokens)]
    if command == "ROLLBACK":
        return [operations.rollback(tokens)]
    if command == "FILTER":
        spec = parse_filter(tokens)
        chosen = filter_records(registry.values(), spec)
        lines = ["FILTER count={}".format(len(chosen))]
        lines.extend(format_threat(record) for record in chosen)
        return lines
    if command == "LEADERBOARD":
        chosen = rank_records(registry.values(), parse_leaderboard(tokens))
        lines = ["LEADERBOARD count={}".format(len(chosen))]
        for rank, record in enumerate(chosen, 1):
            lines.append(
                "RANK {} id={} risk={} severity={} confidence={}".format(
                    rank, record["id"], record["severity"] * 200 + record["confidence"],
                    record["severity"], record["confidence"],
                )
            )
        return lines
    if command == "REPORT":
        args = parse_args(tokens)
        ensure_known(args, {"id"})
        if not args:
            return [format_summary(compute_metrics(registry.values()))]
        if set(args) != {"id"}:
            raise InputError("BAD_ARG")
        record = registry.get(decode_id(require(args, "id")))
        if record is None:
            raise InputError("NOT_FOUND")
        return [format_threat(record)]
    raise InputError("SYNTAX")


def main():
    """Run the deterministic CLI loop until EOF or an exit verb."""
    registry = Registry()
    operations = OperationEngine(registry, JournalLog())
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        parts = tokenize(line)
        command = parts[0]
        if command in ("EXIT", "QUIT"):
            break
        try:
            lines = route(command, parts[1:], operations, registry)
            for output in lines:
                print(output)
        except InputError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
