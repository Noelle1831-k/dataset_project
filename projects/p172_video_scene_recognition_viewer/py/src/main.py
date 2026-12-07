"""Command router and stdin/stdout execution loop."""

import sys
from parser import tokenize
from store import Store
from mutations import handle_video, handle_frame
from query import handle_scene, handle_query
from ranking import handle_top
from analytics import handle_stats
from history import handle_undo

def dispatch(store, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "VIDEO":
        return handle_video(store, args)
    if command == "FRAME":
        return handle_frame(store, args)
    if command == "SCENE":
        return handle_scene(store, args)
    if command == "QUERY":
        return handle_query(store, args)
    if command == "TOP":
        return handle_top(store, args)
    if command == "STATS":
        return handle_stats(store, args)
    if command == "UNDO":
        return handle_undo(store, args)
    return ["ERR CMD"]

def main():
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        result = dispatch(store, tokens)
        for row in result:
            print(row)
    return 0

if __name__ == "__main__":
    sys.exit(main())
