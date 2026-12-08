"""War Front CLI router: stdin line protocol to stdout engine results."""

import sys

import metrics
import ops
import search
from journal import JournalLog
from lexer import LexError, decode_uint, tokenize
from ops import OpError
from registry import Registry

STOP_TOKENS = ("EXIT", "QUIT")


def handle_line(state, line):
    """Dispatch one command line and return (output_lines, should_stop)."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    args = tokens[1:]
    if command in STOP_TOKENS:
        return [], True
    try:
        if command == "REGISTER":
            return ops.apply_register(state["reg"], state["journal"], args), False
        if command == "MOBILIZE":
            return ops.apply_mobilize(state["reg"], state["journal"], args), False
        if command == "ENGAGE":
            return ops.apply_engage(state["reg"], state["journal"], args), False
        if command == "ROLLBACK":
            if args:
                return ["ERR SYNTAX"], False
            depth = state["journal"].rollback(state["reg"])
            if depth is None:
                return ["ERR EMPTY_JOURNAL"], False
            return ["OK ROLLBACK %d" % depth], False
        if command == "FILTER":
            criteria = search.build_criteria(args)
            rows = search.filter_units(state["reg"], criteria)
            if not rows:
                return ["NONE"], False
            return [metrics.render_unit(u) for u in rows], False
        if command == "LEADERBOARD":
            if len(args) != 1:
                return ["ERR SYNTAX"], False
            count = decode_uint(args[0], 1, 100)
            rows = search.top_units(state["reg"], count)
            if not rows:
                return ["NONE"], False
            return [metrics.render_rank(i + 1, u) for i, u in enumerate(rows)], False
        if command == "STATS":
            if args:
                return ["ERR SYNTAX"], False
            return [metrics.render_stats(metrics.compute_stats(state["reg"]))], False
        return ["ERR UNKNOWN_COMMAND"], False
    except (LexError, OpError, search.SearchError) as exc:
        return ["ERR %s" % exc.code], False


def run(lines):
    """Run the protocol over an iterable of raw lines, emitting output."""
    state = {"reg": Registry(), "journal": JournalLog()}
    for raw in lines:
        out, stop = handle_line(state, raw)
        for line in out:
            sys.stdout.write(line + "\n")
        if stop:
            break


def main():
    """Entry point reading stdin until EOF or an exit command."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
