import sys

from parser import parse_command
from store import GameState
from history import History, do_undo
from mutations import do_init, do_name, do_next, do_pause, do_resume, do_tick
from query import format_status
from ranking import format_rank
from analytics import format_stats


def dispatch(state, history, command, args):
    if command == "INIT":
        return do_init(state, history, args)
    if not state.initialized:
        return "ERR NO_INIT"
    if command == "NAME":
        return do_name(state, history, args)
    if command == "TICK":
        return do_tick(state, history, args)
    if command == "PAUSE":
        return do_pause(state, history, args)
    if command == "RESUME":
        return do_resume(state, history, args)
    if command == "NEXT":
        return do_next(state, history, args)
    if command == "UNDO":
        return do_undo(state, history, args)
    if command == "STATUS":
        if len(args) != 0:
            return "ERR ARGS"
        return format_status(state, history)
    if command == "RANK":
        if len(args) != 0:
            return "ERR ARGS"
        return format_rank(state)
    if command == "STATS":
        if len(args) != 0:
            return "ERR ARGS"
        return format_stats(state)
    return "ERR UNKNOWN"


def run(lines):
    state = GameState()
    history = History()
    output = []
    for raw_line in lines:
        parsed = parse_command(raw_line)
        if parsed is None:
            continue
        command, args = parsed
        if command == "QUIT":
            break
        output.append(dispatch(state, history, command, args))
    return "\n".join(output)


def main():
    lines = sys.stdin.read().splitlines()
    text = run(lines)
    if text:
        print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
