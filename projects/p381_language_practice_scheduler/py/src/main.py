"""Command router and stdin/stdout execution loop."""
import sys

from analytics import format_stats, summarize
from history import History
from mutations import dispatch_mutation
from parser import (
    is_blank,
    parse_add,
    parse_del,
    parse_log,
    parse_plan,
    parse_query,
    parse_rank,
    parse_upd,
    tokenize,
)
from query import run_query
from ranking import run_plan, run_rank
from store import Store

MUTATIONS = {"ADD": parse_add, "LOG": parse_log, "UPD": parse_upd, "DEL": parse_del}


def run_mutation(store, history, tokens):
    parser_fn = MUTATIONS[tokens[0]]
    error, payload = parser_fn(tokens)
    if error is not None:
        return [error]
    message, record = dispatch_mutation(store, tokens[0], payload)
    if record is not None:
        history.push(record)
    return [message]


def execute(store, history, tokens):
    command = tokens[0]
    if command in MUTATIONS:
        return run_mutation(store, history, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [history.undo(store)]
    if command == "QUERY":
        error, payload = parse_query(tokens)
        return [error] if error is not None else run_query(store, payload)
    if command == "PLAN":
        error, payload = parse_plan(tokens)
        return [error] if error is not None else run_plan(store, payload)
    if command == "RANK":
        error, payload = parse_rank(tokens)
        return [error] if error is not None else run_rank(store, payload)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [format_stats(summarize(store))]
    return ["ERR SYNTAX"]


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        if is_blank(line):
            continue
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for output in execute(store, history, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
