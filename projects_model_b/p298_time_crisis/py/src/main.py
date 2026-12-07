"""Command router and deterministic stdin-to-stdout mission loop."""
import sys

from lexer import LexError, parse_line, read_int, require_keys
from registry import Repository
from journal import JournalError, JournalLog
from ops import OperationEngine, OperationError
from search import filter_agents
from metrics import leaderboard, report


def dispatch(command, repository, engine, journal):
    """Execute one parsed command, returning output lines and a stop flag."""
    verb = command.verb
    args = command.args
    if verb in ("EXIT", "QUIT"):
        if args:
            raise LexError("SYNTAX")
        return [], True
    if verb == "INIT":
        return [engine.init_agent(args)], False
    if verb == "ENGAGE":
        return [engine.engage(args)], False
    if verb == "RESUPPLY":
        return [engine.resupply(args)], False
    if verb == "ROLLBACK":
        require_keys(args, {"steps"}, ("steps",))
        steps = read_int(args, "steps", 1, 1000)
        undone, depth = journal.rollback(repository, steps)
        return [f"OK ROLLBACK steps={undone} restored={len(repository)} history={depth}"], False
    if verb == "FILTER":
        return filter_agents(repository, args), False
    if verb == "LEADERBOARD":
        return leaderboard(repository, args), False
    if verb == "REPORT":
        return report(repository, args), False
    return ["ERR UNKNOWN_COMMAND"], False


def handle_line(line, repository, engine, journal):
    """Parse and dispatch a line, converting all expected errors to ERR lines."""
    try:
        command = parse_line(line)
        if command is None:
            return [], False
        return dispatch(command, repository, engine, journal)
    except (LexError, OperationError, JournalError) as exc:
        return [f"ERR {exc.code}"], False
    except LookupError:
        return ["ERR NOT_FOUND"], False
    except Exception:
        return ["ERR BAD_ARG"], False


def run(lines):
    """Consume an iterable of input lines and emit protocol lines."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    stop = False
    for line in lines:
        output, stop = handle_line(line, repository, engine, journal)
        for item in output:
            print(item)
        if stop:
            break


def main():
    """Read the complete standard-input stream and exit successfully."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
