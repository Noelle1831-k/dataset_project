"""Table-driven command router and stdin/stdout CLI loop."""

import sys

from lexer import dec_enum, dec_name, split_fields
from metrics import render_report
from ops import OperationEngine
from search import apply_filter, find_route, render_rows


def _route(engine, pairs):
    src = dec_name(pairs, "from", node=True)
    dst = dec_name(pairs, "to", node=True)
    pref = dec_enum(pairs, "pref", ("FASTEST", "SAFEST", "BALANCED"),
                    default="FASTEST")
    found = find_route(engine.repo, src, dst, pref)
    if found is None:
        return ["ERR NOROUTE"]
    cost, hops, path = found
    return ["ROUTE cost=%d hops=%d path=%s" % (cost, hops, ">".join(path))]


def _filter(engine, pairs):
    total, rows = apply_filter(engine.repo, pairs)
    return ["MATCH n=%d" % total] + render_rows(rows)


def dispatch(engine, verb, pairs):
    """Route one already-tokenised command to its handler."""
    if verb == "REGISTER":
        return [engine.register(pairs)]
    if verb == "UPDATE":
        return [engine.update(pairs)]
    if verb == "REMOVE":
        return [engine.remove(pairs)]
    if verb == "INSPECT":
        return [engine.inspect(pairs)]
    if verb == "ROLLBACK":
        return [engine.rollback(pairs)]
    if verb == "FILTER":
        return _filter(engine, pairs)
    if verb == "ROUTE":
        return _route(engine, pairs)
    if verb == "REPORT":
        if pairs:
            raise ValueError("ERR ARG")
        return render_report(engine.repo)
    raise ValueError("ERR SYNTAX")


def run(stream, sink):
    """Consume lines until EOF or an explicit exit verb."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        parsed = split_fields(line)
        if parsed is None:
            sink.append("ERR SYNTAX")
            continue
        verb, pairs = parsed
        if verb in ("EXIT", "QUIT"):
            if pairs:
                sink.append("ERR ARG")
                continue
            break
        try:
            emitted = dispatch(engine, verb, pairs)
        except ValueError as exc:
            emitted = [str(exc)]
        for text in emitted:
            sink.append(text)


def main():
    sink = []
    run(sys.stdin, sink)
    if sink:
        sys.stdout.write("\n".join(sink) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
