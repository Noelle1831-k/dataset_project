"""Command router and stdin -> stdout session loop."""

import sys

import journal
import lexer
import metrics
import ops
import registry
import search

STOP_WORDS = ("EXIT", "QUIT")


def handle(cmd, pairs, engine, log):
    """Route one decoded command to its handler and return output lines."""
    if cmd == "INIT":
        return engine.init(pairs)
    if not engine.active:
        raise lexer.LexError("ERR NO_INIT")
    if cmd == "PLANT":
        return engine.plant(pairs)
    if cmd == "RAISE":
        return engine.raise_animal(pairs)
    if cmd == "TEND":
        return engine.tend(pairs)
    if cmd == "ADVANCE":
        return engine.advance(pairs)
    if cmd == "SELL":
        return engine.sell(pairs)
    if cmd == "FILTER":
        return search.run_filter(engine.reg, pairs)
    if cmd == "REPORT":
        return metrics.run_report(engine.reg)
    if cmd == "ROLLBACK":
        steps = lexer.parse_int(pairs.get("steps"), 1, 64)
        depth = log.rollback(engine.reg, steps)
        if depth is None:
            raise lexer.LexError("ERR ROLLBACK_RANGE")
        return ["OK ROLLBACK steps=%d depth=%d tick=%d cash=%d"
                % (steps, depth, engine.reg.tick, engine.reg.cash)]
    raise lexer.LexError("ERR UNKNOWN_COMMAND")


def run(stream):
    """Consume the session line protocol and emit canonical output."""
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    log = engine.journal
    for raw_line in stream:
        try:
            parsed = lexer.split_line(raw_line)
        except lexer.LexError as err:
            print(err.code)
            continue
        if parsed is None:
            continue
        command, tokens = parsed
        if command in STOP_WORDS:
            break
        try:
            pairs = lexer.decode_pairs(tokens)
            lines = handle(command, pairs, engine, log)
        except lexer.LexError as err:
            print(err.code)
            continue
        for line in lines:
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
