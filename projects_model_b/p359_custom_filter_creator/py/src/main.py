"""Branch-table command router and stdin/stdout CLI loop."""

import sys

from journal import JournalLog
from lexer import split_pairs, tokenize
from metrics import format_error, summarise
from ops import OperationEngine
from registry import Registry
import search

MUTATORS = {
    "CREATE": "create",
    "SET": "set_param",
    "APPLY": "apply_pixel",
    "INSPECT": "inspect",
    "REMOVE": "remove",
    "ROLLBACK": "rollback",
}


def handle_bare(name, count, registry):
    """Route argument-less commands (STATS and the exit verbs)."""
    if count > 0:
        return [], "BAD_KEY", False
    if name == "STATS":
        lines, err = summarise(registry)
        return lines, err, False
    return [], None, True


def route(name, rest, engine, registry):
    """Resolve one command verb into output lines, error code and stop flag."""
    if name in ("EXIT", "QUIT", "STATS"):
        return handle_bare(name, len(rest), registry)
    pairs, err = split_pairs(rest)
    if err is not None:
        return [], err, False
    fields = dict(pairs)
    if name == "FILTER":
        lines, ferr = search.select(registry, fields)
        return lines, ferr, False
    if name == "RANK":
        lines, rerr = search.rank(registry, fields)
        return lines, rerr, False
    method = MUTATORS.get(name)
    if method is None:
        return [], "UNKNOWN_CMD", False
    lines, merr = getattr(engine, method)(fields)
    return lines, merr, False


def run_stream(stream):
    """Read commands until EOF or an exit verb, printing every answer."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in stream:
        line = raw.rstrip("\n")
        tokens = tokenize(line)
        if not tokens:
            continue
        name = tokens[0].upper()
        lines, err, stop = route(name, tokens[1:], engine, registry)
        if err is not None:
            print(format_error(err))
        else:
            for text in lines:
                print(text)
        if stop:
            break
    return 0


def main(argv):
    """Entry point; argv is accepted but unused by the protocol."""
    del argv
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
