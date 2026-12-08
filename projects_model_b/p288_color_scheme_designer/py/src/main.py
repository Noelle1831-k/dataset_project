"""Command router and stdin-to-stdout execution loop."""
import sys
from typing import List, Tuple

from journal import JournalLog
from domain import render_color
from lexer import check_arity, classify, decode_int, decode_role, split_tokens
from metrics import render_report
from ops import OperationEngine
from registry import Repository
from search import filter_palette, leaderboard


def query_filter(engine: OperationEngine, args: List[str]) -> List[str]:
    """Validate a filter triple and render selected color rows."""
    role_token = args[0].upper()
    role = "ALL" if role_token == "ALL" else decode_role(args[0])
    if role is None:
        return ["ERR BAD_ROLE"]
    low = decode_int(args[1], 0, 10000)
    high = decode_int(args[2], 0, 10000)
    if low is None or high is None or low > high:
        return ["ERR BAD_ARG"]
    rows = filter_palette(engine.repo.values(), role, low, high)
    if not rows:
        return ["NONE"]
    return [render_color(color) for color in rows]


def query_leaderboard(engine: OperationEngine, args: List[str]) -> List[str]:
    """Render a top-K ranking with ordinal rank prefixes."""
    limit = decode_int(args[0], 1, 1_000_000)
    if limit is None:
        return ["ERR BAD_ARG"]
    ranked = leaderboard(engine.repo.values(), limit)
    if not ranked:
        return ["NONE"]
    return [
        f"RANK rank={index + 1} id={color.ident} score={color.score}"
        for index, color in enumerate(ranked)
    ]


def route(line: str, engine: OperationEngine) -> Tuple[List[str], bool]:
    """Parse one protocol line and dispatch it to a command handler."""
    tokens = split_tokens(line)
    if not tokens:
        return [], False
    command, args = classify(tokens)
    if command in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARITY"], False
        return [], True
    handlers = {
        "DEFINE": engine.define,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
        "FILTER": lambda rest: query_filter(engine, rest),
        "LEADERBOARD": lambda rest: query_leaderboard(engine, rest),
        "REPORT": lambda rest: render_report(engine.repo.values()),
    }
    handler = handlers.get(command)
    if handler is None:
        return ["ERR UNKNOWN_CMD"], False
    if not check_arity(command, len(args)):
        return ["ERR ARITY"], False
    return handler(args), command in ("EXIT", "QUIT")


def run() -> int:
    """Execute the line protocol until EOF or a valid exit command."""
    engine = OperationEngine(Repository(), JournalLog())
    for line in sys.stdin:
        lines, stop = route(line, engine)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
