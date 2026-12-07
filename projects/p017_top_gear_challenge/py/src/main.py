import sys

from analytics import cmd_stats
from history import undo
from mutations import cmd_add, cmd_drive, cmd_init, cmd_retire, cmd_tune
from parser import split_command
from query import cmd_status
from ranking import cmd_rank
from store import fresh_state


def dispatch(state, line):
    command, args = split_command(line)
    if command is None:
        return None
    if command == "QUIT":
        if args:
            return "ERR BAD_ARGS"
        return None
    if command == "INIT":
        return cmd_init(state, args)
    known = {"ADD", "TUNE", "RETIRE", "DRIVE", "UNDO", "STATUS", "RANK", "STATS"}
    if command not in known:
        return "ERR UNKNOWN"
    if not state.initialized:
        return "ERR NO_INIT"
    if command == "ADD":
        return cmd_add(state, args)
    if command == "TUNE":
        return cmd_tune(state, args)
    if command == "RETIRE":
        return cmd_retire(state, args)
    if command == "DRIVE":
        return cmd_drive(state, args)
    if command == "STATUS":
        return cmd_status(state, args)
    if command == "RANK":
        return cmd_rank(state, args)
    if command == "STATS":
        return cmd_stats(state, args)
    label = undo(state)
    if label is None:
        return "ERR EMPTY_HISTORY"
    return f"OK UNDO {label}"


def main():
    state = fresh_state()
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        result = dispatch(state, line)
        if result is None:
            break
        if isinstance(result, list):
            for item in result:
                print(item)
        else:
            print(result)


if __name__ == "__main__":
    main()
