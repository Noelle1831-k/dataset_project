import sys
from analytics import build_stats
from history import History
from mutations import create_book, create_note, delete_note, toggle_mark, update_note
from parser import parse_int, parse_line, valid_key
from query import find_notes, render_notes
from ranking import top_notes
from store import new_store


def run():
    store = new_store()
    history = History()
    for raw in sys.stdin:
        command, args = parse_line(raw)
        if not command:
            continue
        if command == "QUIT":
            break
        if command == "NEW":
            history.push(store)
            result = create_book(store, args)
            if result.startswith("ERR "):
                history.discard()
        elif command == "ADD":
            history.push(store)
            result = create_note(store, args)
            if result.startswith("ERR "):
                history.discard()
        elif command == "UPD":
            history.push(store)
            result = update_note(store, args)
            if result.startswith("ERR "):
                history.discard()
        elif command == "DEL":
            history.push(store)
            result = delete_note(store, args)
            if result.startswith("ERR "):
                history.discard()
        elif command == "MARK":
            history.push(store)
            result = toggle_mark(store, args)
            if result.startswith("ERR "):
                history.discard()
        elif command == "FIND":
            if len(args) != 1 or not valid_key(args[0]):
                result = "ERR BAD_ARGS"
            else:
                result = render_notes(find_notes(store, args[0]))
        elif command == "TOP":
            value = parse_int(args[0]) if len(args) == 1 else None
            if value is None:
                result = "ERR BAD_INT"
            elif value < 1:
                result = "ERR RANGE"
            else:
                result = render_notes(top_notes(store, value))
        elif command == "STATS":
            result = build_stats(store) if not args else "ERR BAD_ARGS"
        elif command == "UNDO":
            store, result = history.undo(store)
        else:
            result = "ERR BAD_CMD"
        print(result)


if __name__ == "__main__":
    run()
