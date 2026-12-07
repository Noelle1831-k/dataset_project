"""TimeWise command router and stdin to stdout execution loop."""

import sys

import parser
import store
import history
import mutations
import query
import ranking
import analytics


def dispatch(db, hist, tokens):
    """Route one non-empty token vector to its handler."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "QUIT":
        return None
    if command == "ADD":
        return [mutations.add_task(db, hist, args)]
    if command == "UPDATE":
        return [mutations.update_task(db, hist, args)]
    if command == "DEL":
        return [mutations.delete_task(db, hist, args)]
    if command == "DONE":
        return [mutations.complete_task(db, hist, args)]
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR ARG"]
        return [history.undo(db, hist)]
    if command == "PLAN":
        return ranking.handle_plan(db, args)
    if command == "RANK":
        return ranking.handle_rank(db, args)
    if command == "QUERY":
        return query.handle_query(db, args)
    if command == "STATS":
        if len(args) != 0:
            return ["ERR ARG"]
        return analytics.handle_stats(db)
    return ["ERR CMD"]


def run(stream):
    """Consume lines until EOF or QUIT, printing each response."""
    db = store.new_store()
    hist = history.new_history()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        lines = dispatch(db, hist, tokens)
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0


def main():
    """Entry point binding stdin to the engine."""
    status = run(sys.stdin)
    sys.exit(status)


if __name__ == "__main__":
    main()
