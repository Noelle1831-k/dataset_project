"""Table-driven protocol router and stdin-to-stdout process loop."""
import sys
import lexer
import metrics
import search
from journal import JournalLog
from registry import Repository
from ops import OperationEngine

MUTATORS = {
    "INIT": "init",
    "PLAN": "plan",
    "COMPLETE": "complete",
    "ROLLBACK": "rollback",
    "INSPECT": "inspect",
}


def handle_report(fields, repository):
    """Read-only REPORT branch with strict field validation."""
    error = lexer.require_fields(fields, ("athlete",))
    if error:
        return error, None
    athlete = repository.get_athlete(fields["athlete"])
    if athlete is None:
        return "NOT_FOUND", None
    line = metrics.render_report(athlete, repository.completed_plans(athlete.athlete_id))
    return None, [line]


def handle_leaderboard(fields, repository):
    """Read-only LEADERBOARD branch with optional filter and limit."""
    error = lexer.require_fields(fields, (), ("sport", "top"))
    if error:
        return error, None
    sport = None
    if "sport" in fields:
        sport, error = lexer.decode_enum(fields, "sport", search_sports())
        if error:
            return error, None
    limit = 5
    if "top" in fields:
        limit, error = lexer.decode_int(fields, "top", 1, 20)
        if error:
            return error, None
    rows = search.leaderboard(repository, limit, sport)
    return None, metrics.render_leaderboard(rows)


def search_sports():
    """Late import keeps the router table small and import graph explicit."""
    import domain
    return domain.SPORTS


def execute(command, fields, engine, repository):
    """Return (error, output lines, stop flag) for one parsed command."""
    if command in ("EXIT", "QUIT"):
        if fields:
            return "ARG", None, False
        return None, [], True
    if command in MUTATORS:
        method = getattr(engine, MUTATORS[command])
        error, line = method(fields)
        if error:
            return error, None, False
        return None, [line], False
    if command == "REPORT":
        error, lines = handle_report(fields, repository)
        return error, lines, False
    if command == "LEADERBOARD":
        error, lines = handle_leaderboard(fields, repository)
        return error, lines, False
    return "CMD", None, False


def run_stream(stream):
    """Consume protocol lines until EOF or a clean QUIT/EXIT."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in stream:
        line = raw.rstrip("\r\n")
        command, fields, error = lexer.parse_line(line)
        if error == "BLANK":
            continue
        if error:
            print("ERR " + error)
            continue
        error, lines, stop = execute(command, fields, engine, repository)
        if error:
            print("ERR " + error)
            continue
        for output in lines:
            print(output)
        if stop:
            break


def main():
    """Entry point; EOF is a successful shutdown."""
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
