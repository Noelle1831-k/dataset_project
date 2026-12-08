"""Command router and stdin->stdout loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import journal
import lexer
import ops
import registry


def handle_line(line, engine):
    """Dispatch one command line, returning (output_lines, should_stop)."""
    tokens = lexer.tokenize(line)
    if not tokens:
        return [], False
    verb = lexer.command_of(tokens)
    if verb in ("EXIT", "QUIT"):
        return [], True
    raw = lexer.parse_pairs(tokens[1:])
    if raw is None:
        return ["ERR SYNTAX"], False
    args = lexer.pair_map(raw)
    if verb == "DATASET":
        if not lexer.expect_keys(args, ("id", "target", "k")) or len(raw) != 3:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        target = lexer.parse_target(args["target"])
        k = lexer.parse_int(args["k"], 1, 15)
        return engine.create(ident, target, k), False
    if verb == "ADD":
        if not lexer.expect_keys(args, ("id", "row", "label")) or len(raw) != 3:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        row = lexer.parse_row(args["row"])
        label = lexer.parse_int(args["label"], -1000, 1000)
        if ident is None:
            return ["ERR BAD_ARG"], False
        return engine.add(ident, row, label), False
    if verb == "TRAIN":
        if not lexer.expect_keys(args, ("id",)) or len(raw) != 1:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        if ident is None:
            return ["ERR BAD_ARG"], False
        return engine.train(ident), False
    if verb == "PREDICT":
        if not lexer.expect_keys(args, ("id", "row")) or len(raw) != 2:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        row = lexer.parse_row(args["row"])
        if ident is None:
            return ["ERR BAD_ARG"], False
        return engine.predict(ident, row), False
    if verb == "EVAL":
        if not lexer.expect_keys(args, ("id",)) or len(raw) != 1:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        if ident is None:
            return ["ERR BAD_ARG"], False
        return engine.evaluate(ident), False
    if verb == "UNDO":
        if not lexer.expect_keys(args, ("id",)) or len(raw) != 1:
            return ["ERR SYNTAX"], False
        ident = lexer.parse_id(args["id"])
        if ident is None:
            return ["ERR BAD_ARG"], False
        return engine.undo(ident), False
    if verb == "REPORT":
        if len(raw) != 0:
            return ["ERR SYNTAX"], False
        return engine.report(), False
    return ["ERR SYNTAX"], False


def run(stream):
    """Consume the line stream and write canonical responses."""
    reg = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(reg, log)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        lines, stop = handle_line(line, engine)
        for out in lines:
            sys.stdout.write(out + "\n")
        if stop:
            break
    sys.stdout.flush()
    return 0


def main():
    """Process entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
