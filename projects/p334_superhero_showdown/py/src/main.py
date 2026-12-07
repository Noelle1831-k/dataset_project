import sys

from analytics import count_active, stats_report
from history import History
from mutations import add_hero, fight, train_hero
from parser import parse_bounded, tokenize
from query import find_by_name, hero_report, range_report
from ranking import top_report
from store import Store


def report_command(store, tokens):
    if len(tokens) < 2:
        return "ERR ARG"
    mode = tokens[1].upper()
    if mode == "TOP":
        return top_report(store, tokens)
    if mode == "HERO":
        return hero_report(store, tokens)
    if mode == "RANGE":
        return range_report(store, tokens)
    if mode == "STATS":
        if len(tokens) != 2:
            return "ERR ARG"
        return stats_report(store)
    if mode == "FIND":
        return find_by_name(store, tokens)
    return "ERR MODE"


def undo_command(store, history, tokens):
    if len(tokens) != 2:
        return "ERR ARG"
    steps, code = parse_bounded(tokens[1], 0, 512)
    if code:
        return "ERR " + code
    restored = history.undo(store, steps)
    return "OK UNDO %d" % restored


def dispatch(store, history, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        if len(tokens) != 1:
            return "ERR ARG"
        store.reset()
        history.clear()
        return "OK INIT"
    if command == "ADD":
        return add_hero(store, history, tokens)
    if command == "TRAIN":
        return train_hero(store, history, tokens)
    if command == "FIGHT":
        return fight(store, history, tokens)
    if command == "UNDO":
        return undo_command(store, history, tokens)
    if command == "REPORT":
        return report_command(store, tokens)
    return "ERR CMD"


def run(stdin):
    store = Store()
    history = History()
    for raw_line in stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            reply = dispatch(store, history, tokens)
        except Exception:
            reply = "ERR CMD"
        print(reply)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
