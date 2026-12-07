import sys

from analytics import format_stats, summarize
from history import History
from mutations import apply_add, apply_delete, apply_undo, apply_update
from parser import (
    AppError,
    ParseError,
    parse_add,
    parse_id,
    parse_list,
    parse_stats,
    parse_top,
    parse_update,
)
from query import filter_matches, list_matches
from ranking import performance_score, rank_matches
from store import Store


def format_record(record):
    return "MATCH {} {} {} {} {} {} {} {}".format(
        record["id"],
        record["sport"],
        record["player"],
        record["goals"],
        record["assists"],
        record["minutes"],
        record["rating"],
        performance_score(record),
    )


def dispatch(tokens, store, history):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        action, key = apply_add(store, history, parse_add(args))
        return ["OK {} {}".format(action, key)]
    if command == "UPDATE":
        action, key = apply_update(store, history, parse_update(args))
        return ["OK {} {}".format(action, key)]
    if command == "DELETE":
        action, key = apply_delete(store, history, parse_id(args))
        return ["OK {} {}".format(action, key)]
    if command == "UNDO":
        if len(args) != 0:
            raise ParseError("SYNTAX")
        action, key = apply_undo(store, history)
        return ["OK UNDO {} {}".format(action, key)]
    if command == "LIST":
        sport, minimum = parse_list(args)
        matches = list_matches(store, sport, minimum)
        lines = ["LIST {}".format(len(matches))]
        for record in matches:
            lines.append(format_record(record))
        return lines
    if command == "TOP":
        limit, sport = parse_top(args)
        matches = filter_matches(store, sport, None)
        ranked = rank_matches(matches, limit)
        lines = ["TOP {}".format(len(ranked))]
        for index, pair in enumerate(ranked, 1):
            lines.append("RANK {} {} {}".format(index, pair[0]["id"], pair[1]))
        return lines
    if command == "STATS":
        sport = parse_stats(args)
        summary = summarize(filter_matches(store, sport, None))
        return [format_stats(summary)]
    raise ParseError("UNKNOWN")


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = line.split()
        if tokens[0].upper() == "QUIT":
            break
        try:
            for output in dispatch(tokens, store, history):
                print(output)
        except AppError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
