"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import tokenize
from store import Store
from history import History, undo_command
from mutations import add_scene, update_scene, delete_scene, link_scenes
from query import query_scenes
from ranking import rank_scenes
from analytics import stats_scenes

EXIT_WORDS = ("QUIT", "EOF")


def dispatch(store, hist, tokens):
    verb = tokens[0].upper()
    args = tokens[1:]
    if verb == "ADD":
        return add_scene(store, hist, args)
    if verb == "UPD":
        return update_scene(store, hist, args)
    if verb == "DEL":
        return delete_scene(store, hist, args)
    if verb == "UNDO":
        return undo_command(store, hist, args)
    if verb == "LINK":
        return link_scenes(store, hist, args)
    if verb == "QUERY":
        return query_scenes(store, args)
    if verb == "RANK":
        return rank_scenes(store, args)
    if verb == "STATS":
        return stats_scenes(store, args)
    return "ERR BAD_CMD"


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        tokens = tokenize(raw.rstrip("\n"))
        if len(tokens) == 0:
            continue
        if tokens[0].upper() in EXIT_WORDS:
            break
        try:
            line = dispatch(store, hist, tokens)
        except Exception:
            line = "ERR INTERNAL"
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
