import sys

from history import History
from mutations import execute as mutate
from parser import parse_int, tokenize
from query import execute as query
from store import Store


def handle_undo(store, history, tokens):
    if len(tokens) != 2:
        return "ERR BAD_ARGS"
    count = parse_int(tokens[1])
    if count is None:
        return "ERR BAD_ARGS"
    if count < 1 or count > 100000:
        return "ERR RANGE"
    actual = history.undo(count, store)
    return "UNDONE %d" % actual


def dispatch(store, history, tokens):
    command = tokens[0]
    if command == "QUERY":
        return query(store, tokens)
    if command == "UNDO":
        return handle_undo(store, history, tokens)
    return mutate(store, history, tokens)


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(store, history, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
