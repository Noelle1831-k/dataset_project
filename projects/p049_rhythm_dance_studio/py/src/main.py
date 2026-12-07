"""stdin-to-stdout command loop for the studio simulator."""
import sys
from parser import parse_int, tokenize
from store import new_state
from mutations import hire, open_class, book, run_class
from history import clear_history, undo
from query import handle_query


def dispatch(state, tokens):
    """Execute one command and return (new_state, output lines)."""
    command = tokens[0]
    args = tokens[1:]
    if command == "INIT":
        if len(args) != 1:
            return state, ["ERR SYNTAX"]
        cash = parse_int(args[0], 0, 1000000000)
        if cash is None:
            return state, ["ERR RANGE"]
        clear_history()
        return new_state(cash), ["OK INIT " + str(cash)]
    if command == "HIRE":
        return state, [hire(state, args)]
    if command == "OPEN":
        return state, [open_class(state, args)]
    if command == "BOOK":
        return state, [book(state, args)]
    if command == "RUN":
        return state, [run_class(state, args)]
    if command == "UNDO":
        if args:
            return state, ["ERR SYNTAX"]
        restored = undo(state)
        if restored is None:
            return state, ["ERR NO_HISTORY"]
        return restored[0], [restored[1]]
    if command == "QUERY":
        return state, handle_query(state, args)
    return state, ["ERR UNKNOWN"]


def main():
    """Read protocol lines until QUIT or EOF."""
    state = new_state(0)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            state, lines = dispatch(state, tokens)
        except Exception:
            lines = ["ERR INTERNAL"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
