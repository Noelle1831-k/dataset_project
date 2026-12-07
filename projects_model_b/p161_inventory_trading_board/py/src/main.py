"""Table router and the stdin -> stdout line-protocol engine loop."""

import sys
import lexer
import registry
import journal
import ops


def dispatch(engine, tokens):
    # Uppercase verbs only; identifiers keep their exact spelling.
    cmd = lexer.upper_token(tokens[0])
    if cmd == "REGISTER":
        return engine.register(tokens), False
    if cmd == "POST":
        return engine.post(tokens), False
    if cmd == "BUY":
        return engine.buy(tokens), False
    if cmd == "REMOVE":
        return engine.remove(tokens), False
    if cmd == "FILTER":
        return engine.filter_board(tokens), False
    if cmd == "RATE":
        return engine.rate(tokens), False
    if cmd == "ROLLBACK":
        return engine.rollback(tokens), False
    if cmd == "EXIT" or cmd == "QUIT":
        return [], True
    return ["ERR UNKNOWN_CMD " + cmd], False


def run(stream):
    board = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(board, log)
    for raw in stream:
        text = raw.strip()
        if not text:
            continue
        tokens = lexer.tokenize(text)
        if not tokens:
            continue
        try:
            lines, stop = dispatch(engine, tokens)
        except Exception:
            lines, stop = ["ERR BAD_ARG internal"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
