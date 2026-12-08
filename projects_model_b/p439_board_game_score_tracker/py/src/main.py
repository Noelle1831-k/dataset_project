"""Table-driven stdin/stdout command router for the score tracker."""

import sys

from lexer import LexError, tokenize
from registry import Registry
from ops import OperationEngine
from journal import Journal
from search import filter_players, leaderboard
from metrics import report


def dispatch(tokens, registry, engine):
    """Route one token list to its handler, or None for unknown verbs."""
    verb = tokens[0].upper()
    if verb == "REGISTER":
        return engine.register(tokens)
    if verb == "UPDATE":
        return engine.update(tokens)
    if verb == "REMOVE":
        return engine.remove(tokens)
    if verb == "ROLLBACK":
        return engine.rollback(tokens)
    if verb == "FILTER":
        return filter_players(registry, tokens)
    if verb == "LEADERBOARD":
        return leaderboard(registry, tokens)
    if verb == "REPORT":
        return report(registry, tokens)
    return None


def render_error(err):
    """Canonical one-line error rendering."""
    return "ERR %s %s=%s" % (err.code, err.field, err.value)


def run(lines, out):
    """Consume protocol lines eagerly, flushing every response line."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        stripped = raw.strip()
        if not stripped:
            continue
        tokens = tokenize(stripped)
        verb = tokens[0].upper()
        if verb in ("EXIT", "QUIT"):
            out.write("BYE\n")
            out.flush()
            return 0
        try:
            result = dispatch(tokens, registry, engine)
            if result is None:
                raise LexError("SYNTAX", "unknown_command", tokens[0])
            for line in result:
                out.write(line + "\n")
        except LexError as err:
            out.write(render_error(err) + "\n")
        out.flush()
    return 0


def main():
    """Stream stdin so replies appear before the stream reaches EOF."""
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
