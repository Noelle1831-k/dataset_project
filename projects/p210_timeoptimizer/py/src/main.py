"""TimeOptimizer CLI: stdin line protocol dispatcher and execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import tokenize
from store import Store


def handle_undo(store, undo_stack, raw):
    if len(raw) != 0:
        return ["ERR SYNTAX"]
    if not undo_stack.can_undo():
        return ["ERR EMPTY"]
    undo_stack.undo(store)
    return ["OK UNDO"]


def run_command(store, undo_stack, line):
    tokens = tokenize(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    raw = tokens[1:]
    if command == "ADD":
        return [mutations.add_task(store, undo_stack, raw)]
    if command == "UPD":
        return [mutations.update_task(store, undo_stack, raw)]
    if command == "DEL":
        return [mutations.delete_task(store, undo_stack, raw)]
    if command == "UNDO":
        return handle_undo(store, undo_stack, raw)
    if command == "PLAN":
        return ranking.handle_plan(store, raw)
    if command == "RANK":
        return ranking.handle_rank(store, raw)
    if command == "QUERY":
        return query.handle_query(store, raw)
    if command == "STATS":
        return analytics.handle_stats(store, raw)
    if command == "LIST":
        return query.handle_list(store, raw)
    return ["ERR SYNTAX"]


def main():
    store = Store()
    undo_stack = history.History()
    output = []
    for line in sys.stdin:
        stripped = line.strip()
        if not stripped:
            continue
        if stripped.upper() == "QUIT":
            break
        output.extend(run_command(store, undo_stack, stripped))
    if output:
        print("\n".join(output))
    return 0


if __name__ == "__main__":
    sys.exit(main())
