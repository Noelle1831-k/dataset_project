"""Table-driven command router and stdin -> stdout CLI loop."""

import sys

from domain import ERR_BAD_ARG, ERR_BAD_FILTER, ERR_NO_PHOTO, ERR_SYNTAX
from lexer import parse_id, parse_int, tokenize
from metrics import render_inspect
from ops import OperationEngine
from registry import Registry
from search import filter_photos, resolve_key, resolve_op


class Router:
    """Dispatches canonical command tokens to engine or query handlers."""

    def __init__(self):
        self.registry = Registry()
        self.engine = OperationEngine(self.registry)
        self.table = {
            "LOAD": self.engine.load,
            "PAINT": self.engine.paint,
            "MASK": self.engine.mask,
            "APPLY": self.engine.apply,
            "ROLLBACK": self.engine.rollback,
            "INSPECT": self.inspect,
            "FILTER": self.filter,
        }

    def dispatch(self, toks):
        """Route one token list, returning the output lines it produced."""
        handler = self.table.get(toks[0].upper())
        if handler is None:
            return [ERR_SYNTAX]
        return handler(toks)

    def inspect(self, toks):
        """Report raster statistics for a single photo."""
        if len(toks) != 2:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        photo = self.registry.find(pid)
        if photo is None:
            return [ERR_BAD_ARG if pid is None else ERR_NO_PHOTO]
        return [render_inspect(photo)]

    def filter(self, toks):
        """List photo identifiers satisfying a numeric predicate."""
        if len(toks) != 4:
            return [ERR_SYNTAX]
        key = resolve_key(toks[1])
        op = resolve_op(toks[2])
        if key is None or op is None:
            return [ERR_BAD_FILTER]
        value = parse_int(toks[3])
        if value is None:
            return [ERR_BAD_ARG]
        hits = filter_photos(self.registry.all(), key, op, value)
        listing = ",".join(hits) if hits else "-"
        return ["OK FILTER count=%d ids=%s" % (len(hits), listing)]


def run(stream, sink):
    """Consume input lines until EOF or EXIT, writing result lines."""
    router = Router()
    for raw in stream:
        line = raw.strip()
        if line == "":
            continue
        toks = tokenize(line)
        if toks is None:
            sink(ERR_SYNTAX)
            continue
        command = toks[0].upper()
        if command in ("EXIT", "QUIT"):
            return 0
        for output in router.dispatch(toks):
            sink(output)
    return 0


def main():
    """Wire stdin to the router and stdout to a line sink."""
    def sink(text):
        sys.stdout.write(text + "\n")

    return run(sys.stdin, sink)


if __name__ == "__main__":
    sys.exit(main())
