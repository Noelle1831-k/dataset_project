"""Command router and stdin -> stdout protocol loop."""

import sys

from domain import efficiency
from journal import JournalLog
from lexer import TokenError, decode_int, parse_pairs, require, split_verb
from metrics import (compute_stats, render_board_header, render_filter_header,
                     render_inspect, render_rank, render_report, render_row)
from ops import OperationEngine
from registry import Registry
from search import (leaderboard, read_board_args, read_spec, select,
                    sort_value)

EXIT_VERBS = ("EXIT", "QUIT")


def handle_filter(fields, registry):
    """FILTER -> header plus ordered rows."""
    spec = read_spec(fields)
    kept = select(registry.records(), spec)
    lines = [render_filter_header(len(kept))]
    for record in kept:
        lines.append(render_row(record))
    return lines


def handle_board(fields, registry):
    """LEADERBOARD -> header plus at most K ranked rows."""
    top, metric = read_board_args(fields)
    ranked = leaderboard(registry.records(), metric, top)
    lines = [render_board_header(len(ranked), metric)]
    position = 0
    while position < len(ranked):
        record = ranked[position]
        lines.append(render_rank(position + 1, record, metric,
                                sort_value(record, metric)))
        position += 1
    return lines


def handle_report(fields, registry):
    """REPORT -> single detailed line, or NOT_FOUND."""
    for key in fields:
        if key != "id":
            raise TokenError("BAD_ARG")
    rid = decode_int(require(fields, "id"), 1, 99_999)
    record = registry.get(rid)
    if record is None:
        raise TokenError("NOT_FOUND")
    return [render_report(record)]


def handle_inspect(fields, registry, journal):
    """INSPECT -> one aggregate dashboard line."""
    if fields:
        raise TokenError("BAD_ARG")
    stats = compute_stats(registry.records())
    return [render_inspect(stats, registry, journal)]


def dispatch(verb, fields, engine, registry, journal):
    """Table-driven verb dispatch; unknown verbs raise UNKNOWN."""
    if verb == "REGISTER":
        return engine.register(fields)
    if verb == "UPDATE":
        return engine.update(fields)
    if verb == "REMOVE":
        return engine.remove(fields)
    if verb == "ROLLBACK":
        return engine.rollback(fields)
    if verb == "FILTER":
        return handle_filter(fields, registry)
    if verb == "LEADERBOARD":
        return handle_board(fields, registry)
    if verb == "REPORT":
        return handle_report(fields, registry)
    if verb == "INSPECT":
        return handle_inspect(fields, registry, journal)
    raise TokenError("UNKNOWN")


def run(stream):
    """Read commands until EOF or an exit verb; never abort mid-stream."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        if not raw.strip():
            continue
        try:
            verb, tokens = split_verb(raw)
            if verb in EXIT_VERBS:
                break
            fields = parse_pairs(tokens)
            lines = dispatch(verb, fields, engine, registry, journal)
        except TokenError as err:
            lines = ["ERR " + err.code]
        except Exception:
            lines = ["ERR BAD_ARG"]
        for line in lines:
            print(line)


def main():
    """CLI entry point."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
