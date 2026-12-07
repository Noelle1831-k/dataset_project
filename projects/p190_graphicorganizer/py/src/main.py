"""GraphicOrganizer stdin/stdout command loop."""

import sys

from analytics import compute_overlap, compute_stats
from history import History
from mutations import add_element, apply_undo, delete_element, update_element
from parser import parse_element, parse_layer, parse_rank, split_fields
from query import list_items
from ranking import rank_summary
from store import Store


def emit_error(code):
    print("ERR " + code)


def run_command(command, args, store, history):
    """Dispatch one command; return False only when the session should end."""
    if command == "QUIT":
        return False
    if command == "ADD":
        item, error = parse_element(args)
        if error is not None:
            emit_error(error)
            return True
        error = add_element(store, history, item)
        if error is not None:
            emit_error(error)
        else:
            print("OK ADD " + item["id"])
        return True
    if command == "UPDATE":
        item, error = parse_element(args)
        if error is not None:
            emit_error(error)
            return True
        error = update_element(store, history, item)
        if error is not None:
            emit_error(error)
        else:
            print("OK UPDATE " + item["id"])
        return True
    if command == "DELETE":
        if len(args) != 1:
            emit_error("SYNTAX")
            return True
        error = delete_element(store, history, args[0])
        if error is not None:
            emit_error(error)
        else:
            print("OK DELETE " + args[0])
        return True
    if command == "UNDO":
        if args:
            emit_error("SYNTAX")
            return True
        undone = apply_undo(store, history)
        if undone is None:
            emit_error("UNDO_EMPTY")
        else:
            print("OK UNDO " + undone[0] + " " + undone[1])
        return True
    if command == "LIST":
        layer, error = parse_layer(args)
        if error is not None:
            emit_error(error)
            return True
        items = list_items(store, layer)
        print("LIST " + str(len(items)))
        for item in items:
            print(str(item["id"]) + " " + str(item["x"]) + " " + str(item["y"])
                  + " " + str(item["w"]) + " " + str(item["h"]) + " "
                  + str(item["layer"]) + " " + item["label"])
        return True
    if command == "TOP":
        limit, error = parse_rank(args)
        if error is not None:
            emit_error(error)
            return True
        rows = rank_summary(store.ordered(), limit)
        print("TOP " + str(len(rows)))
        for rank, ident, area in rows:
            print(str(rank) + " " + ident + " " + str(area))
        return True
    if command == "OVERLAP":
        if args:
            emit_error("SYNTAX")
            return True
        result = compute_overlap(store)
        print("OVERLAP " + str(result["pairs"]) + " " + str(result["total"])
              + " " + str(result["max"]))
        if result["best"] is not None:
            best = result["best"]
            print("PAIR " + best[0][0] + " " + best[0][1] + " " + str(best[1]))
        return True
    if command == "STATS":
        if args:
            emit_error("SYNTAX")
            return True
        summary = compute_stats(store)
        print("STATS " + str(summary["count"]) + " " + str(summary["total"])
              + " " + str(summary["mean"]) + " " + str(summary["minx"]) + " "
              + str(summary["miny"]) + " " + str(summary["maxx"]) + " "
              + str(summary["maxy"]) + " " + str(len(summary["layers"])))
        for layer, count in summary["layers"]:
            print("LAYER " + str(layer) + " " + str(count))
        return True
    emit_error("COMMAND")
    return True


def main():
    store = Store()
    history = History()
    running = True
    for line in sys.stdin:
        if not line.strip():
            continue
        fields = split_fields(line)
        if not fields:
            continue
        running = run_command(fields[0].upper(), fields[1:], store, history)
        if not running:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
