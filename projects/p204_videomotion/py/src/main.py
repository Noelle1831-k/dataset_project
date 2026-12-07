"""VideoMotion command router and stdin-to-stdout execution loop."""

import sys

from analytics import summarize
from history import History
from mutations import Mutations
from parser import MAX_TIME, CommandError, parse_event_args, parse_int, require_count, tokens
from query import query_range
from ranking import top_events
from store import Store


def dispatch(line, store, mutations):
    """Execute one non-empty protocol line and return output records."""
    items = tokens(line)
    command = items[0]
    if command == "ADD":
        ident, start, end, score = parse_event_args(items)
        if not mutations.add(ident, start, end, score):
            return ["ERR DUP_ID"]
        return ["OK ADD %d" % ident]
    if command == "UPDATE":
        ident, start, end, score = parse_event_args(items)
        if not mutations.update(ident, start, end, score):
            return ["ERR NOT_FOUND"]
        return ["OK UPDATE %d" % ident]
    if command == "DELETE":
        require_count(items, 2)
        ident = parse_int(items[1], 1, 1000000000)
        if not mutations.delete(ident):
            return ["ERR NOT_FOUND"]
        return ["OK DELETE %d" % ident]
    if command == "UNDO":
        require_count(items, 1)
        ident = mutations.undo()
        if ident is None:
            return ["ERR NO_UNDO"]
        return ["OK UNDO %d" % ident]
    if command == "QUERY":
        require_count(items, 3)
        low = parse_int(items[1], 0, MAX_TIME)
        high = parse_int(items[2], 0, MAX_TIME)
        if low >= high:
            raise CommandError("ERR ARG")
        selected = query_range(store, low, high)
        output = ["OK QUERY %d" % len(selected)]
        for event in selected:
            output.append(
                "E %d %d %d %d" % (event.ident, event.start, event.end, event.score)
            )
        return output
    if command == "RANK":
        require_count(items, 2)
        limit = parse_int(items[1], 1, 1000000)
        selected = top_events(store, limit)
        output = ["OK RANK %d" % len(selected)]
        for event in selected:
            output.append("R %d %d" % (event.ident, event.score))
        return output
    if command == "STATS":
        require_count(items, 1)
        count, duration, coverage, mean, median = summarize(store)
        return ["OK STATS %d %d %d %d %d" % (count, duration, coverage, mean, median)]
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    mutations = Mutations(store, history)
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        if line == "QUIT":
            break
        try:
            for record in dispatch(line, store, mutations):
                print(record)
        except CommandError as failure:
            print(failure.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
