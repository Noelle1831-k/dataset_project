"""Command router and stdin/stdout execution loop."""

import sys

import parser as pr
import mutations
import query
import ranking
import analytics
from store import Store
from history import History

MUTATORS = {
    "ADD": mutations.add_media,
    "UPD": mutations.update_media,
    "DEL": mutations.delete_media,
    "RENAME": mutations.apply_rename,
}


def cmd_undo(store, hist, args):
    if len(args) > 1:
        raise pr.CmdError("ARG")
    count = 1
    if args:
        value = pr.parse_int(args[0])
        if value is None:
            raise pr.CmdError("ARG")
        if value < 1 or value > pr.HIST_MAX:
            raise pr.CmdError("RANGE")
        count = value
    left = hist.undo(count, store)
    return "OK UNDO %d %d" % (count, left)


def handle(store, hist, parts):
    cmd = parts[0].upper()
    args = parts[1:]
    actor = MUTATORS.get(cmd)
    if actor is not None:
        snap = store.snapshot()
        line = actor(store, args)
        hist.record(snap)
        return [line]
    if cmd == "UNDO":
        return [cmd_undo(store, hist, args)]
    if cmd == "LIST":
        return query.list_files(store, args)
    if cmd == "RANK":
        return ranking.rank(store, args)
    if cmd == "STATS":
        pr.arity(args, 0)
        return [analytics.stats(store)]
    raise pr.CmdError("CMD")


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        text = raw.strip()
        if not text:
            continue
        parts = pr.tokenize(text)
        if not parts:
            continue
        if parts[0].upper() == "QUIT":
            break
        try:
            lines = handle(store, hist, parts)
        except pr.CmdError as err:
            print("ERR " + err.code)
            continue
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
