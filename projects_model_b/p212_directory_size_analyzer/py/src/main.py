"""Command router and deterministic stdin-to-stdout loop."""

import sys

from lexer import ParseError, parse_pairs, tokenize, to_id
from metrics import render_filter, render_inspect, render_report
from ops import OperationEngine, pressure

REGISTER_KEYS = ("id", "path", "bytes", "files", "tier", "depth", "status")
UPDATE_KEYS = ("id", "bytes", "files", "depth", "tier", "status")
FILTER_KEYS = ("tier", "status", "min_bytes", "max_bytes", "depth",
               "sort", "order", "limit")
SCHEMAS = {
    "REGISTER": REGISTER_KEYS,
    "UPDATE": UPDATE_KEYS,
    "REMOVE": ("id",),
    "ROLLBACK": ("steps",),
    "FILTER": FILTER_KEYS,
    "REPORT": (),
    "INSPECT": ("id",),
}


def dispatch(engine, cmd, pairs):
    """Execute one decoded command and return output lines."""
    if cmd == "REGISTER":
        return [engine.register(pairs)]
    if cmd == "UPDATE":
        return [engine.update(pairs)]
    if cmd == "REMOVE":
        return [engine.remove(pairs)]
    if cmd == "ROLLBACK":
        return [engine.rollback(pairs)]
    if cmd == "FILTER":
        return render_filter(engine.registry, pairs)
    if cmd == "REPORT":
        return render_report(engine.registry, pressure(engine.registry.total))
    if "id" not in pairs:
        raise ParseError("ARG_REQUIRED", "missing id")
    return [render_inspect(engine.registry, to_id(pairs["id"]))]


def run(text, out):
    """Process the whole input stream, returning process exit code."""
    engine = OperationEngine()
    for raw in text.splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        try:
            cmd, tokens = tokenize(line)
            if cmd in ("EXIT", "QUIT"):
                break
            schema = SCHEMAS.get(cmd)
            if schema is None:
                raise ParseError("SYNTAX", "unknown command " + cmd)
            pairs = parse_pairs(tokens, schema)
            for line_out in dispatch(engine, cmd, pairs):
                out.write(line_out + "\n")
        except ParseError as err:
            out.write("ERR " + err.code + "\n")
    return 0


def main():
    """Entry point reading stdin and writing stdout."""
    code = run(sys.stdin.read(), sys.stdout)
    return code


if __name__ == "__main__":
    sys.exit(main())
