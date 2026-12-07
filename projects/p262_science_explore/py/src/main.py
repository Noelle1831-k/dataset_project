"""stdin/stdout dispatcher for the Science Explore laboratory."""

import sys
import parser
import mutations
import history
import query
import ranking
import analytics
from store import Store


def dispatch(store, tokens):
    """Route one already-tokenized command to its implementation module."""
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return mutations.add(store, args)
    if command == "SET":
        return mutations.update(store, args)
    if command == "DEL":
        return mutations.delete(store, args)
    if command == "RUN":
        return mutations.run(store, args)
    if command == "UNDO":
        if args:
            return ["ERR ARG"]
        return history.undo(store)
    if command == "QUERY":
        return query.search(store, args)
    if command == "RANK":
        return ranking.rank(store, args)
    if command == "STATS":
        return analytics.stats(store, args)
    return ["ERR CMD"]


def main():
    """Consume commands until EOF or QUIT, printing one response per command."""
    store = Store()
    for raw in sys.stdin:
        tokens = parser.split_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT" and len(tokens) == 1:
            break
        for line in dispatch(store, tokens):
            print(line)


if __name__ == "__main__":
    main()
