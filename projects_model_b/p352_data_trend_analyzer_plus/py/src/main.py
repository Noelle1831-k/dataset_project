#!/usr/bin/env python3
"""stdin-to-stdout command router for the Data Trend Analyzer Plus."""

import sys

from domain import STATUS_CODES, ST_OK
from journal import JournalLog
from lexer import LexError, parse_line
from metrics import forecast_lines
from ops import OperationEngine
from registry import Registry
from search import filter_lines


def execute(command, args, registry, engine):
    """Dispatch one parsed command and return output lines."""
    if command == "REGISTER":
        status = engine.register(args)
        if status != ST_OK:
            return [], status
        series = registry.find(args["id"])
        return ["OK REGISTER id={} label={}".format(args["id"], series.label)], ST_OK
    if command == "INGEST":
        status = engine.ingest(args)
        if status != ST_OK:
            return [], status
        series = registry.find(args["id"])
        return ["OK INGEST id={} n={} value={}".format(
            args["id"], len(series.values), series.values[-1])], ST_OK
    if command == "REVISE":
        status = engine.revise(args)
        if status != ST_OK:
            return [], status
        series = registry.find(args["id"])
        return ["OK REVISE id={} point={} value={} n={}".format(
            args["id"], args["point"], series.values[int(args["point"]) - 1],
            len(series.values))], ST_OK
    if command == "ROLLBACK":
        status = engine.rollback(args)
        if status != ST_OK:
            return [], status
        return ["OK ROLLBACK steps={} undone={}".format(args["steps"], args["steps"])], ST_OK
    if command == "FILTER":
        status, lines = filter_lines(registry, args)
        return lines, status
    if command == "FORECAST":
        status, lines = forecast_lines(registry, args)
        return lines, status
    return [], None


def main():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in sys.stdin:
        try:
            parsed = parse_line(raw_line)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                if args:
                    print("ERR ARG")
                    continue
                break
            if command not in ("REGISTER", "INGEST", "REVISE", "ROLLBACK",
                               "FILTER", "FORECAST"):
                print("ERR CMD")
                continue
            lines, status = execute(command, args, registry, engine)
            if status is None:
                print("ERR CMD")
            elif status != ST_OK:
                print("ERR " + STATUS_CODES[status])
            else:
                for line in lines:
                    print(line)
        except LexError as exc:
            print("ERR " + exc.code)
        except (ValueError, IndexError, KeyError):
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
