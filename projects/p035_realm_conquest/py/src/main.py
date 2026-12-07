import sys
from store import Store
from mutations import init_game, add_realm, train, move
from history import undo
from query import list_realms
from ranking import rank
from analytics import stats


def dispatch(store, line):
    tokens = line.split()
    if not tokens:
        return []
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "INIT":
        return [init_game(store, args)]
    if command == "ADD":
        return [add_realm(store, args)]
    if command == "TRAIN":
        return [train(store, args)]
    if command == "MOVE":
        return [move(store, args)]
    if command == "UNDO":
        return [undo(store, args)]
    if command == "LIST":
        return list_realms(store, args)
    if command == "RANK":
        return rank(store, args)
    if command == "STATS":
        return stats(store, args)
    if command == "QUIT":
        return None
    return ["ERR CMD"]


def run(stream):
    store = Store()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            output = dispatch(store, line)
        except Exception:
            output = ["ERR INTERNAL"]
        if output is None:
            break
        for row in output:
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
