"""stdin/stdout command router for Strategic Domination."""
import sys

from analytics import stats_command
from history import History
from mutations import attack, fortify, recruit
from parser import parse_command, parse_uint
from query import dispatch_query
from ranking import rank_command
from store import GameState, MAX_PROV, new_game


def handle(state, history, command, args):
    """Execute one parsed command and return its output text."""
    if command == "INIT":
        if len(args) != 1:
            return "ERR SYNTAX"
        count = parse_uint(args[0])
        if count is None or count < 1 or count > MAX_PROV:
            return "ERR ARG"
        fresh = new_game(count)
        history.clear()
        state.__dict__.update(fresh.__dict__)
        return "OK INIT {}".format(count)
    if state.n == 0:
        return "ERR STATE"
    if command == "RECRUIT":
        if len(args) != 2:
            return "ERR SYNTAX"
        pid, units = parse_uint(args[0]), parse_uint(args[1])
        if pid is None or units is None:
            return "ERR ARG"
        return recruit(state, history, pid, units)
    if command == "ATTACK":
        if len(args) != 3:
            return "ERR SYNTAX"
        source, target, units = (parse_uint(args[0]), parse_uint(args[1]),
                                 parse_uint(args[2]))
        if source is None or target is None or units is None:
            return "ERR ARG"
        return attack(state, history, source, target, units)
    if command == "FORTIFY":
        if len(args) != 2:
            return "ERR SYNTAX"
        pid, points = parse_uint(args[0]), parse_uint(args[1])
        if pid is None or points is None:
            return "ERR ARG"
        return fortify(state, history, pid, points)
    if command == "QUERY":
        return dispatch_query(state, args)
    if command == "RANK":
        if len(args) != 1:
            return "ERR SYNTAX"
        k = parse_uint(args[0])
        if k is None:
            return "ERR ARG"
        return rank_command(state, k)
    if command == "STATS":
        return "ERR SYNTAX" if args else stats_command(state)
    if command == "UNDO":
        if args:
            return "ERR SYNTAX"
        restored = history.undo()
        if restored is None:
            return "ERR NOUNDO"
        state.__dict__.update(restored.__dict__)
        return "OK UNDO {}".format(state.turns)
    return "ERR SYNTAX"


def main():
    """Read protocol lines until QUIT or EOF."""
    state = GameState()
    history = History()
    for raw in sys.stdin:
        command, args = parse_command(raw)
        if command is None:
            continue
        if command == "QUIT":
            break
        try:
            output = handle(state, history, command, args)
        except (ValueError, IndexError, KeyError):
            output = "ERR SYNTAX"
        if output:
            print(output)


if __name__ == "__main__":
    main()
