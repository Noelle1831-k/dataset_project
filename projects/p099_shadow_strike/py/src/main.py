"""Shadow Strike command dispatcher and stdin execution loop."""

import sys

from analytics import stats_line
from history import clear as clear_history
from history import undo as undo_history
from mutations import add as add_target
from mutations import remove as remove_target
from mutations import strike as strike_target
from mutations import update as update_target
from parser import CommandError, bounded_int, require_count, tokenize, valid_name
from query import run_query
from ranking import run_rank
from store import new_state, reset_state


def dispatch(state, history, tokens):
    """Execute one tokenized command and return (text, should_quit)."""
    command = tokens[0].upper()
    if command == "INIT":
        require_count(tokens, 0)
        reset_state(state)
        clear_history(history)
        return "OK INIT", False
    if command == "ADD":
        require_count(tokens, 4)
        tid = tokens[1]
        zone = tokens[2]
        if not valid_name(tid) or not valid_name(zone):
            raise CommandError("BAD_ID")
        difficulty = bounded_int(tokens[3], 1, 100)
        value = bounded_int(tokens[4], 0, 10000)
        return add_target(state, history, tid, zone, difficulty, value), False
    if command == "UPDATE":
        require_count(tokens, 3)
        if not valid_name(tokens[1]):
            raise CommandError("BAD_ID")
        return update_target(state, history, tokens[1], tokens[2], tokens[3]), False
    if command == "REMOVE":
        require_count(tokens, 1)
        if not valid_name(tokens[1]):
            raise CommandError("BAD_ID")
        return remove_target(state, history, tokens[1]), False
    if command == "STRIKE":
        require_count(tokens, 3)
        if not valid_name(tokens[1]):
            raise CommandError("BAD_ID")
        power = bounded_int(tokens[2], 1, 100)
        stealth = bounded_int(tokens[3], 0, 100)
        return strike_target(state, history, tokens[1], power, stealth), False
    if command == "UNDO":
        require_count(tokens, 0)
        remaining = undo_history(history, state)
        return "OK UNDO " + str(remaining), False
    if command == "QUERY":
        require_count(tokens, 3)
        zone = tokens[1]
        if zone != "-" and not valid_name(zone):
            raise CommandError("BAD_ID")
        status = tokens[2].lower()
        if status not in ("-", "active", "down"):
            raise CommandError("BAD_FIELD")
        minimum = bounded_int(tokens[3], 0, 10000)
        return run_query(state, zone, status, minimum), False
    if command == "RANK":
        require_count(tokens, 1)
        limit = bounded_int(tokens[1], 1, 100)
        return run_rank(state, limit), False
    if command == "STATS":
        require_count(tokens, 0)
        return stats_line(state), False
    if command == "QUIT":
        require_count(tokens, 0)
        return "OK QUIT", True
    raise CommandError("BAD_CMD")


def main():
    """Read commands until EOF or QUIT, always recovering from errors."""
    state = new_state()
    history = []
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        try:
            output, should_quit = dispatch(state, history, tokens)
        except CommandError as error:
            print("ERR " + error.code)
            continue
        except Exception:
            print("ERR SYNTAX")
            continue
        print(output)
        if should_quit:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
