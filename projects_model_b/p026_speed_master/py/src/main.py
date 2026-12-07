"""Table-driven command router and stdin/stdout CLI loop."""
import sys

import metrics
import search
from journal import JournalLog
from lexer import TokenError, bounded, parse_id, parse_int, require, split_pairs
from ops import OperationEngine
from registry import Registry

K_LIMIT = (1, 50)
STEPS_LIMIT = (1, 100)
MUTATING = ("REGISTER", "TRACK", "LAP")


def dispatch(command, pairs, engine):
    """Route one decoded command to its handler."""
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "TRACK":
        return engine.track(pairs)
    if command == "LAP":
        return engine.lap(pairs)
    if command == "FORM":
        return engine.form(pairs)
    if command == "RANK":
        return handle_rank(pairs, engine.reg)
    if command == "REPORT":
        return handle_report(pairs, engine.reg)
    if command == "ROLLBACK":
        return handle_rollback(pairs, engine)
    raise TokenError("BAD_SYNTAX")


def handle_rank(pairs, registry):
    """Validate RANK arguments and build the leaderboard slice."""
    track_raw, k_raw = require(pairs, ("track", "k"))
    track_id = parse_id(track_raw)
    if not registry.has_track(track_id):
        raise TokenError("NOT_FOUND")
    limit = bounded(parse_int(k_raw), *K_LIMIT)
    entries = search.rank(registry, track_id, limit)
    if not entries:
        raise TokenError("EMPTY")
    return search.format_rank(entries, registry, track_id)


def handle_report(pairs, registry):
    """Validate REPORT and delegate the rollup."""
    require(pairs, ())
    if not registry.laps:
        raise TokenError("EMPTY")
    return metrics.format_report(registry)


def handle_rollback(pairs, engine):
    """Rewind the journal and restore the surviving snapshot."""
    (steps_raw,) = require(pairs, ("steps",))
    steps = bounded(parse_int(steps_raw), *STEPS_LIMIT)
    if steps > engine.journal.depth():
        raise TokenError("RANGE")
    state = engine.journal.target(steps)
    engine.journal.rewind(steps)
    engine.reg.restore(state)
    cars, tracks, laps, _clean = engine.reg.counts()
    return [
        "ROLLBACK steps=%d cars=%d tracks=%d laps=%d"
        % (steps, cars, tracks, laps)
    ]


def run(stream, out):
    """Consume the stdin protocol until EXIT, QUIT or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, pairs = split_pairs(line)
        except TokenError as exc:
            out.write("ERR %s\n" % exc.code)
            continue
        if command in ("EXIT", "QUIT"):
            return 0
        try:
            for rendered in dispatch(command, pairs, engine):
                out.write(rendered + "\n")
        except TokenError as exc:
            out.write("ERR %s\n" % exc.code)
    return 0


def main():
    """Entry point for the Speed Master engine."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
