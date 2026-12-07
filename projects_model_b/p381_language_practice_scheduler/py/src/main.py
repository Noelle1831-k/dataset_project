"""Table/branch command router and stdin -> stdout CLI loop."""
import sys

from domain import DomainError
from lexer import (LexError, decode_command, decode_ident, decode_int,
                   require_arity, split_tokens)
from metrics import report_lines
from ops import OperationEngine
from search import decode_filter, filter_sessions, leaderboard


def dispatch(engine, tokens):
    """Route one token vector; return output lines or None to stop."""
    command = decode_command(tokens[0])
    if command == "EXIT" or command == "QUIT":
        return None
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "LOG":
        return engine.log(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "FILTER":
        skill, min_minutes, min_score = decode_filter(tokens)
        return filter_sessions(engine.registry, skill, min_minutes, min_score)
    if command == "LEADERBOARD":
        require_arity(tokens, 2)
        k = decode_int(tokens[1], 1, 100)
        return leaderboard(engine.registry, k)
    if command == "REPORT":
        require_arity(tokens, 2)
        lang = decode_ident(tokens[1])
        return report_lines(engine.registry, lang)
    if command == "ROLLBACK":
        require_arity(tokens, 2)
        steps = decode_int(tokens[1], 0, 1000)
        undone = engine.journal.undo(engine.registry, steps)
        return ["OK rolled_back={} journal={} entities={}".format(
            undone, engine.journal.size(), engine.registry.count())]
    raise LexError("BAD_CMD")


def run(stream):
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    count = 0
    for raw in stream:
        tokens = split_tokens(raw)
        if not tokens:
            continue
        count = count + 1
        try:
            lines = dispatch(engine, tokens)
        except (LexError, DomainError) as err:
            print("ERR " + err.code)
            continue
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0 if count >= 0 else 1


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
