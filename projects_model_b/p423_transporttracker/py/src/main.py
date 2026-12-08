"""Command table, branch router and stdin -> stdout CLI loop."""

import sys

import journal
import metrics
import ops
import registry
import search
import lexer

MAX_TOKENS = lexer.MAX_TOKENS
STOP_WORDS = ("EXIT", "QUIT")


def dispatch(engine, repo, tokens):
    """Route one token list; return (output_lines, should_stop)."""
    command = tokens[0]
    args = tokens[1:]
    if command in STOP_WORDS:
        if args:
            raise lexer.LexError(lexer.ERR_SYNTAX, command)
        return [], True
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return search.render_filter(repo, args), False
    if command == "LEADERBOARD":
        return search.render_leaderboard(repo, args), False
    if command == "REPORT":
        if args:
            raise lexer.LexError(lexer.ERR_SYNTAX, command)
        return metrics.render_report(repo), False
    raise lexer.LexError(lexer.ERR_SYNTAX, command)


def run(stream):
    """Consume protocol lines until EOF, EXIT or QUIT."""
    repo = registry.Repository()
    log = journal.JournalLog()
    engine = ops.OperationEngine(repo, log)
    stopped = False
    for raw in stream:
        if stopped:
            break
        try:
            tokens = lexer.tokenize(raw)
            if not tokens:
                continue
            if len(tokens) > MAX_TOKENS:
                raise lexer.LexError(lexer.ERR_SYNTAX, "tokens")
            lines, stopped = dispatch(engine, repo, tokens)
        except lexer.LexError as err:
            print(err.code)
            continue
        for line in lines:
            print(line)
    return 0


def main():
    """Entry point returning the mandated zero exit code."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
