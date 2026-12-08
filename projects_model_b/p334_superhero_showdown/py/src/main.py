"""Command router and the deterministic stdin -> stdout event loop."""

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def leaderboard(engine, fields):
    """Validate LEADERBOARD arguments and render the selected top-K rows."""
    err = lexer.reject_unknown(fields, ("k", "min"))
    if err is not None:
        return ["ERR " + err]
    limit, err = ops.field_int(fields, "k", domain.TOPK_MIN, domain.TOPK_MAX)
    if err is not None:
        return ["ERR " + err]
    floor = 0
    if "min" in fields:
        floor, err = lexer.decode_range(fields["min"], domain.DAMAGE_MIN, domain.DAMAGE_MAX)
        if err is not None:
            return ["ERR " + err]
    heroes = search.top_heroes(engine.registry, limit, floor)
    return metrics.leaderboard_lines(heroes)


def report(engine, fields):
    """Render either the global rollup or one villain's live state."""
    err = lexer.reject_unknown(fields, ("vid",))
    if err is not None:
        return ["ERR " + err]
    if "vid" not in fields:
        return [metrics.report_line(engine.registry, engine.journal)]
    vid = fields["vid"]
    if not lexer.valid_id(vid):
        return ["ERR SYNTAX"]
    villain = engine.registry.villain(vid)
    if villain is None:
        return ["ERR NO_VILLAIN"]
    return [metrics.villain_line(villain)]


def dispatch(engine, raw_line):
    """Route one raw line; returns (output lines, stop flag)."""
    tokens = lexer.split_tokens(raw_line)
    if not tokens:
        return [], False
    command = tokens[0]
    if command == "EXIT" or command == "QUIT":
        return [], True
    fields, err = lexer.decode_kv(tokens[1:])
    if err is not None:
        return ["ERR " + err], False
    if command == "ROSTER":
        return engine.roster(fields), False
    if command == "SUMMON":
        return engine.summon(fields), False
    if command == "STRIKE":
        return engine.strike(fields), False
    if command == "ROLLBACK":
        return engine.rollback(fields), False
    if command == "LEADERBOARD":
        return leaderboard(engine, fields), False
    if command == "REPORT":
        return report(engine, fields), False
    return ["ERR CMD"], False


def run(stream=None):
    """Consume stdin until EOF or EXIT, flushing canonical lines."""
    if stream is None:
        stream = sys.stdin
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    for line in stream:
        lines, stop = dispatch(engine, line)
        for output in lines:
            sys.stdout.write(output + "\n")
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
