"""stdin-to-stdout sleep protocol loop and command router."""
import sys
from lexer import ParseError, tokenize
from domain import MIN_GOAL, MAX_GOAL
from registry import Repository
from journal import JournalLog
from ops import Engine, handle_register, handle_log, handle_update, handle_remove, handle_rollback
from search import handle_query
from metrics import handle_report

def dispatch(engine, cmd, pairs):
    """Route one command; handlers raise ParseError for recoverable failures."""
    if cmd == "REGISTER":
        return [handle_register(engine, pairs)]
    if cmd == "LOG":
        return [handle_log(engine, pairs)]
    if cmd == "UPDATE":
        return [handle_update(engine, pairs)]
    if cmd == "REMOVE":
        return [handle_remove(engine, pairs)]
    if cmd == "ROLLBACK":
        return [handle_rollback(engine, pairs)]
    if cmd == "QUERY":
        return handle_query(engine.repo, pairs)
    if cmd == "REPORT":
        return handle_report(engine.repo, pairs)
    raise ParseError("ERR UNKNOWN")

def run():
    """Execute the deterministic line protocol until EOF or EXIT."""
    repo = Repository()
    journal = JournalLog()
    journal.capture(repo)
    engine = Engine(repo, journal)
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            cmd, pairs = tokenize(raw)
            if cmd in ("EXIT", "QUIT"):
                if pairs:
                    raise ParseError("ERR SYNTAX")
                break
            for line in dispatch(engine, cmd, pairs):
                print(line)
        except ParseError as err:
            print(str(err))
        except ValueError as err:
            print(str(err) if str(err).startswith("ERR ") else "ERR INTERNAL")
    return 0

if __name__ == "__main__":
    sys.exit(run())
