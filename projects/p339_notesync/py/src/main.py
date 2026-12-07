"""NoteSync+ stdin -> stdout command loop."""

import sys

import analytics
import history
import mutations
import parser
import ranking
import store as store_mod


def dispatch(st, hist, verb, argv):
    """Route one parsed command to its handler, returning output lines."""
    if verb == "CREATE":
        return mutations.handle_create(st, hist, argv)
    if verb == "EDIT":
        return mutations.handle_edit(st, hist, argv)
    if verb == "TAG":
        return mutations.handle_tag(st, hist, argv)
    if verb == "DEL":
        return mutations.handle_del(st, hist, argv)
    if verb == "SYNC":
        return mutations.handle_sync(st, argv)
    if verb == "HIST":
        return history.handle_hist(st, argv)
    if verb == "RESTORE":
        return history.handle_restore(st, hist, argv)
    if verb == "UNDO":
        return history.handle_undo(st, hist, argv)
    if verb == "RANK":
        return ranking.handle_rank(st, argv)
    if verb == "STATS":
        return analytics.handle_stats(st, argv)
    return ["ERR CMD"]


def run(lines):
    """Execute the whole protocol; output is emitted line by line via print."""
    st = store_mod.Store()
    hist = history.History()
    for raw in lines:
        fields = parser.tokenize(raw)
        if len(fields) == 0:
            continue
        verb = fields[0].upper()
        if verb == "QUIT":
            break
        argv = tuple(fields[1:])
        for line in dispatch(st, hist, verb, argv):
            print(line)


def main():
    """Read all input eagerly; the engine is a pure batch state machine."""
    data = sys.stdin.read()
    run(data.splitlines())


if __name__ == "__main__":
    main()
