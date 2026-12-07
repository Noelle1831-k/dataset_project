"""stdin-to-stdout command loop for the Decorator engine."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def dispatch(store, history, fields):
    parsed = parser.parse_mutation(fields)
    if isinstance(parsed, str):
        return ["ERR " + parsed]
    command, args = parsed
    if command != "QUERY":
        return [mutations.apply(store, history, command, args)]
    sub = args[0]
    if sub in ("list", "filter", "box", "find"):
        return query.run_query(store, args)
    if sub == "top":
        return ranking.run_top(store, args[1], args[2])
    if sub == "hist":
        return ranking.run_hist(store, args[1])
    if sub == "stats":
        return analytics.run_stats(store)
    return ["ERR CMD"]


def run_stream(stream):
    store = Store()
    history = History()
    for raw in stream:
        fields = parser.tokenize(raw)
        if not fields:
            continue
        if fields[0] == "QUIT":
            if len(fields) == 1:
                break
            print("ERR ARGS")
            continue
        try:
            lines = dispatch(store, history, fields)
        except (KeyError, IndexError, ValueError):
            lines = ["ERR STATE"]
        for line in lines:
            print(line)
    return 0


def main():
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
