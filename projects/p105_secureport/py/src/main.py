"""SecurePort command dispatcher and stdin->stdout execution loop."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics


def dispatch(registry, hist, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if args:
        for token in args:
            if len(token) == 0:
                return ["ERR SYNTAX"]
    if command == "ADD":
        return mutations.add_port(registry, hist, args)
    if command == "UPD":
        return mutations.update_port(registry, hist, args)
    if command == "DEL":
        return mutations.delete_port(registry, hist, args)
    if command == "CONN":
        return mutations.connect(registry, hist, args)
    if command == "LIST":
        return query.list_ports(registry, args)
    if command == "SCAN":
        return query.range_scan(registry, args)
    if command == "TOP":
        return ranking.top_ports(registry, args)
    if command == "STATS":
        if args:
            return ["ERR ARG"]
        return analytics.stats(registry)
    if command == "UNDO":
        if args:
            return ["ERR ARG"]
        return history.undo(registry, hist)
    return ["ERR SYNTAX"]


def run(stream):
    registry = store.new_store()
    hist = history.new_history()
    for line in stream:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for out in dispatch(registry, hist, tokens):
            print(out)
        sys.stdout.flush()


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
