"""Command router and stdin -> stdout simulation loop."""

import sys

from domain import MAX_LEVEL, MAX_STRUCTURES
from lexer import int_arg, parse_command
from metrics import format_header, format_row, summarize
from ops import OperationEngine
from search import filter_structures, resolve_kind, sort_structures, top_k, valid_sort

REPORT_KEYS = {"type", "minlevel", "sort", "top"}


def handle_report(engine, pairs):
    """Resolve filters, print the header and then one row per structure."""
    if set(pairs) - REPORT_KEYS:
        print("ERR BAD_ARG")
        return "BAD_ARG"
    if not engine.realm.initialized:
        print("ERR NO_KINGDOM")
        return "NO_KINGDOM"
    kind, err = resolve_kind(pairs.get("type"))
    if err:
        print("ERR " + err)
        return err
    minlevel, err = int_arg(pairs, "minlevel", default=1, required=False)
    if err or minlevel < 1 or minlevel > MAX_LEVEL:
        print("ERR BAD_VALUE")
        return "BAD_VALUE"
    mode = pairs.get("sort", "score")
    if not valid_sort(mode):
        print("ERR BAD_ARG")
        return "BAD_ARG"
    limit, err = int_arg(pairs, "top", default=None, required=False)
    if err or (limit is not None and (limit < 1 or limit > MAX_STRUCTURES)):
        print("ERR BAD_VALUE")
        return "BAD_VALUE"
    matched = filter_structures(engine.realm.structures, kind, minlevel)
    ordered = top_k(sort_structures(matched, mode), limit)
    summary = summarize(matched)
    print(format_header(summary, len(ordered)))
    for item in ordered:
        print(format_row(item))
    return "OK"


def dispatch(engine, verb, pairs):
    """Route one decoded command to its handler."""
    if verb == "INIT":
        return engine.init(pairs)
    if verb == "BUILD":
        return engine.build(pairs)
    if verb == "UPGRADE":
        return engine.upgrade(pairs)
    if verb == "TICK":
        return engine.tick(pairs)
    if verb == "DIPLOMACY":
        return engine.diplomacy(pairs)
    if verb == "MARCH":
        return engine.march(pairs)
    if verb == "REPORT":
        return handle_report(engine, pairs)
    if verb == "ROLLBACK":
        return engine.rollback(pairs)
    print("ERR UNKNOWN_CMD")
    return "UNKNOWN_CMD"


def run(stream):
    """Consume every input line, never aborting on malformed commands."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        verb, pairs, err = parse_command(line)
        if err:
            print("ERR " + err)
            continue
        if verb in ("EXIT", "QUIT"):
            if pairs:
                print("ERR BAD_ARG")
                continue
            return 0
        dispatch(engine, verb, pairs)
    return 0


def main():
    """Entry point returning the process exit status."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
