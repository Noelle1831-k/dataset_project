"""Table-driven stdin/stdout command loop."""
import sys

from domain import role_from_text
from journal import JournalLog
from lexer import decode_args, parse_int, tokenize
from metrics import member_report, rank_line, summary_line
from ops import OperationEngine
from registry import Repository
from search import filter_members, leaderboard, next_appointment


def perform_report(engine, tokens):
    """Dispatch member inspection or filtered leaderboard reporting."""
    args = decode_args(tokens)
    if args is None:
        return "ERR SYNTAX"
    repository = engine.repository
    if "id" in args and len(args) == 1:
        member = repository.get_member(args["id"])
        if member is None:
            return "ERR NOT_FOUND"
        count = len(repository.appointments_for(member.id))
        return member_report(member, count, next_appointment(repository, member.id))
    if set(args) - {"metric", "top", "role", "min_age", "max_age"}:
        return "ERR SYNTAX"
    if "metric" not in args or "top" not in args:
        return "ERR SYNTAX"
    metric = args["metric"]
    top = parse_int(args["top"], 1, 20)
    if metric not in ("score", "bmi", "steps", "weight", "logs") or top is None:
        return "ERR BAD_ARG"
    role = None
    if "role" in args:
        role = role_from_text(args["role"])
        if role is None:
            return "ERR BAD_ARG"
    low = parse_int(args.get("min_age", "0"), 0, 120)
    high = parse_int(args.get("max_age", "120"), 0, 120)
    if low is None or high is None or low > high:
        return "ERR BAD_ARG"
    selected = filter_members(repository.ordered_members(), role, low, high)
    rows = leaderboard(selected, metric, top)
    lines = [rank_line(index + 1, member, metric)
             for index, member in enumerate(rows)]
    lines.append(summary_line(selected))
    return "\n".join(lines)


def dispatch(engine, command, tokens):
    """Map a command word to its operation and return output lines."""
    args = decode_args(tokens)
    if command in ("REGISTER", "UPDATE", "REMOVE", "LOG", "SCHEDULE", "ROLLBACK"):
        method = getattr(engine, command.lower())
        return method(args)
    if command == "REPORT":
        return perform_report(engine, tokens)
    if command == "EXIT" or command == "QUIT":
        return "STOP" if not tokens else "ERR SYNTAX"
    return "ERR UNKNOWN_COMMAND"


def run():
    """Read commands until EOF or an explicit exit."""
    engine = OperationEngine(Repository(), JournalLog())
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        output = dispatch(engine, tokens[0].upper(), tokens[1:])
        if output == "STOP":
            break
        if output:
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
