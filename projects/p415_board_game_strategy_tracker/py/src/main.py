import sys

from analytics import do_stats
from history import History, do_undo
from mutations import do_add, do_del, do_init, do_upd
from parser import err, split_fields, upper
from query import do_query
from ranking import do_top
from store import Store

def dispatch(store, hist, fields):
    """Route one tokenised command; returns a list of output lines."""
    cmd = upper(fields[0])
    if cmd == "INIT":
        return [do_init(store, fields)]
    if not store.active:
        return [err("NO_SESSION")]
    if cmd == "ADD":
        return [do_add(store, hist, fields)]
    if cmd == "UPD":
        return [do_upd(store, hist, fields)]
    if cmd == "DEL":
        return [do_del(store, hist, fields)]
    if cmd == "UNDO":
        return [do_undo(store, hist, fields)]
    if cmd == "QUERY":
        return do_query(store, fields)
    if cmd == "TOP":
        return do_top(store, fields)
    if cmd == "STATS":
        if len(fields) != 1:
            return [err("SYNTAX")]
        return do_stats(store)
    return [err("SYNTAX")]


def run():
    store = Store()
    hist = History()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        fields = split_fields(line)
        if not fields:
            continue
        if upper(fields[0]) == "QUIT":
            break
        for out in dispatch(store, hist, fields):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(run())
