"""stdin/stdout command router for the lyric analyzer."""
import sys
from journal import JournalLog
from lexer import LexError, tokenize, text_arg, reject_unknown
from metrics import calculate, render_analysis
from ops import OperationEngine
from registry import Registry
from search import Searcher


def dispatch(verb, fields, engine, searcher, registry):
    """Execute one command and return (lines, should_stop)."""
    if verb in ("EXIT", "QUIT"):
        if fields:
            raise LexError("ARG")
        return [], True
    if verb == "REGISTER":
        return engine.register(fields), False
    if verb == "UPDATE":
        return engine.update(fields), False
    if verb == "REMOVE":
        return engine.remove(fields), False
    if verb == "ROLLBACK":
        return engine.rollback(fields), False
    if verb == "ANALYZE":
        reject_unknown(fields, {"id"})
        sid = text_arg(fields, "id", limit=20)
        song = registry.get(sid)
        if song is None:
            raise LexError("NOT_FOUND")
        return render_analysis(song, calculate(song)), False
    if verb == "FILTER":
        return searcher.filter(fields), False
    if verb == "LEADERBOARD":
        return searcher.leaderboard(fields), False
    raise LexError("UNKNOWN")


def run(stream):
    """Consume line-protocol input with recovery after every error."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    searcher = Searcher(registry)
    for raw in stream:
        try:
            verb, fields, present = tokenize(raw)
            if not present:
                continue
            lines, stop = dispatch(verb, fields, engine, searcher, registry)
            for line in lines:
                print(line)
            if stop:
                break
        except LexError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
