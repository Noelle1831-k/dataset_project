"""Table router and stdin-to-stdout CLI loop."""
import sys
from journal import JournalLog
from metrics import report
from ops import OperationEngine
from registry import Registry
from search import leaderboard, search_documents
import lexer


def dispatch(verb, fields, engine, registry, journal):
    """Route one parsed command to its owning module."""
    if verb == "CREATE":
        return engine.create(fields)
    if verb == "EDIT":
        return engine.edit(fields)
    if verb == "UNDO":
        return engine.undo(fields)
    if verb == "REMOVE":
        return engine.remove(fields)
    if verb == "SEARCH":
        return search_documents(registry.ordered(), fields)
    if verb == "REPORT":
        return report(registry, journal, fields)
    if verb == "LEADERBOARD":
        return leaderboard(registry.ordered(), fields)
    return False, [], "SYNTAX"


def run() -> int:
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in sys.stdin:
        if not line.strip():
            continue
        verb, fields, error = lexer.parse_line(line)
        if error is not None:
            print("ERR %s" % error)
            continue
        if verb in ("EXIT", "QUIT"):
            break
        ok, lines, code = dispatch(verb, fields, engine, registry, journal)
        if ok:
            for output in lines:
                print(output)
        else:
            print("ERR %s" % code)
    return 0


if __name__ == "__main__":
    sys.exit(run())
