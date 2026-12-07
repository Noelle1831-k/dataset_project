"""stdin -> stdout dispatcher for the ScheduleTracker protocol."""

import sys

from analytics import stats
from history import History
from mutations import add_task, delete_task, update_task
from parser import CommandError, tokenize
from query import query_day
from ranking import plan_day, rank_top
from store import Store


def build_router(store, history):
    """Map command names to handlers taking the token list."""

    def handle_add(args):
        return [add_task(store, history, args)]

    def handle_update(args):
        return [update_task(store, history, args)]

    def handle_delete(args):
        return [delete_task(store, history, args)]

    def handle_query(args):
        return query_day(store, args)

    def handle_rank(args):
        return rank_top(store, args)

    def handle_plan(args):
        return plan_day(store, args)

    def handle_stats(args):
        if len(args) > 0:
            raise CommandError("E_ARG")
        return stats(store)

    def handle_undo(args):
        count = history.undo_arg(args)
        if history.depth() == 0:
            raise CommandError("E_UNDO")
        applied = history.undo(store, count)
        return ["U " + str(applied) + " " + str(history.depth())]

    return {
        "ADD": handle_add,
        "UPDATE": handle_update,
        "DEL": handle_delete,
        "QUERY": handle_query,
        "RANK": handle_rank,
        "PLAN": handle_plan,
        "STATS": handle_stats,
        "UNDO": handle_undo,
    }


def run(stream):
    """Consume the line protocol until EOF, QUIT or explicit EOF token."""
    store = Store()
    history = History()
    router = build_router(store, history)
    for raw in stream:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = tokenize(line)
        command = tokens[0].upper()
        if command == "QUIT" or command == "EOF":
            break
        handler = router.get(command)
        if handler is None:
            print("ERR E_CMD")
            continue
        try:
            for line_out in handler(tokens[1:]):
                print(line_out)
        except CommandError as exc:
            print("ERR " + exc.code)
        except ValueError:
            print("ERR E_ARG")
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    main()
