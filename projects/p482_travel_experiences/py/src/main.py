import sys

from parser import tokenize
from store import Store
from mutations import add, update, delete, book, cancel, review, pref
from history import History, undo
from query import find
from ranking import recommend
from analytics import stats

HANDLERS = {
    "ADD": add,
    "UPD": update,
    "DEL": delete,
    "BOOK": book,
    "CANCEL": cancel,
    "REVIEW": review,
    "PREF": pref,
    "FIND": find,
    "REC": recommend,
    "STATS": stats,
}


def run(text):
    store = Store()
    hist = History()
    out = []
    for line in text.splitlines():
        tokens = tokenize(line)
        if not tokens:
            continue
        cmd = tokens[0].upper()
        if cmd == "QUIT":
            break
        if cmd == "UNDO":
            out.extend(undo(store, hist))
            continue
        handler = HANDLERS.get(cmd)
        if handler is None:
            out.append("ERR PARSE")
            continue
        out.extend(handler(store, hist, tokens))
    return out


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)


if __name__ == "__main__":
    main()
