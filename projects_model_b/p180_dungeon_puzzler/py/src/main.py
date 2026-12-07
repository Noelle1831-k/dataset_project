"""Command router and stdin -> stdout loop for the Dungeon Puzzler engine."""

import sys

from domain import DEFAULT_FOCUS, DEFAULT_MAXHP
from journal import JournalLog, apply_rollback
from lexer import arg_int, parse_line, validate_args
from metrics import render_filter, render_stats
from ops import NOT_INIT, enter_room, register_room, solve_room, use_hint
from registry import Repository
from search import select_rooms


def handle_init(repo, journal, args):
    """Reset the run with validated or default player capacities."""
    maxhp = arg_int(args, "maxhp", DEFAULT_MAXHP)
    focus = arg_int(args, "focus", DEFAULT_FOCUS)
    repo.reset(maxhp, focus)
    journal.clear()
    return "OK INIT maxhp={0} focus={1} hp={2}".format(maxhp, focus, repo.hp)


def dispatch(repo, journal, cmd, args):
    """Route one validated command to its handler and return (lines, stop)."""
    if cmd in ("EXIT", "QUIT"):
        return ["OK BYE"], True
    if cmd == "INIT":
        return [handle_init(repo, journal, args)], False
    if cmd == "ROOM":
        return [register_room(repo, journal, args)], False
    if cmd == "ENTER":
        return [enter_room(repo, journal, args)], False
    if cmd == "HINT":
        return [use_hint(repo, journal, args)], False
    if cmd == "SOLVE":
        return [solve_room(repo, journal, args)], False
    if not repo.initialized:
        return [NOT_INIT], False
    if cmd == "ROLLBACK":
        return [apply_rollback(repo, journal, arg_int(args, "n", 1))], False
    if cmd == "FILTER":
        return render_filter(select_rooms(repo, args)), False
    if cmd == "STATS":
        return render_stats(repo), False
    return ["ERR SYNTAX unknown_cmd=" + cmd], False


def process_line(repo, journal, line):
    """Parse, validate and execute one raw input line."""
    parsed = parse_line(line)
    if parsed is None:
        return [], False
    if "error" in parsed:
        return [parsed["error"]], False
    command = parsed["cmd"]
    args = parsed["args"]
    error = validate_args(command, args)
    if error is not None:
        return [error], False
    return dispatch(repo, journal, command, args)


def run(stream):
    """Consume the line protocol until EOF, EXIT or QUIT."""
    repo = Repository()
    journal = JournalLog()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        lines, stop = process_line(repo, journal, line)
        for line_out in lines:
            print(line_out)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
