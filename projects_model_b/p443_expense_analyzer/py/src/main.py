"""Stdin/stdout command router for the deterministic expense analyzer."""

import sys

import lexer
from lexer import LexError
from ops import OperationEngine


def _arity(tokens, expected):
    """Enforce an exact command arity."""
    if len(tokens) != expected:
        raise LexError("SYNTAX")


def route(engine, command, tokens):
    """Decode arguments and dispatch one parsed command."""
    if command == "REGISTER":
        _arity(tokens, 4)
        return engine.register(
            lexer.decode_id(tokens[1]),
            lexer.decode_category(tokens[2]),
            lexer.decode_amount(tokens[3]),
        )
    if command == "UPDATE":
        _arity(tokens, 4)
        return engine.update(
            lexer.decode_id(tokens[1]),
            lexer.decode_category(tokens[2]),
            lexer.decode_amount(tokens[3]),
        )
    if command == "REMOVE":
        _arity(tokens, 2)
        return engine.remove(lexer.decode_id(tokens[1]))
    if command == "BUDGET":
        _arity(tokens, 3)
        return engine.budget(
            lexer.decode_category(tokens[1]),
            lexer.decode_amount(tokens[2]),
        )
    if command == "ROLLBACK":
        _arity(tokens, 2)
        return engine.rollback(lexer.decode_steps(tokens[1]))
    if command == "REPORT":
        if len(tokens) == 1:
            return engine.report()
        if len(tokens) == 2:
            return engine.report(lexer.decode_category(tokens[1]))
        raise LexError("SYNTAX")
    if command == "LEADERBOARD":
        if len(tokens) == 2:
            return engine.leaderboard(lexer.decode_k(tokens[1]))
        if len(tokens) == 3:
            return engine.leaderboard(
                lexer.decode_k(tokens[1]), lexer.decode_category(tokens[2])
            )
        raise LexError("SYNTAX")
    raise LexError("UNKNOWN_COMMAND")


def run(instream, outstream):
    """Consume protocol lines until EOF or an explicit stop command."""
    engine = OperationEngine()
    while True:
        line = instream.readline()
        if line == "":
            break
        tokens = lexer.tokenize(line)
        if not tokens:
            continue
        try:
            command = lexer.command_of(tokens)
            if command in ("EXIT", "QUIT"):
                _arity(tokens, 1)
                outstream.write("BYE\n")
                break
            lines = route(engine, command, tokens)
        except LexError as error:
            lines = ["ERR %s" % error.code]
        for output in lines:
            outstream.write(output + "\n")
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
