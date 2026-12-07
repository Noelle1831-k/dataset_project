import sys

from parser import tokenize
from store import Store
from history import History
from mutations import add_task, update_task, delete_task, set_progress
from query import list_tasks
from ranking import rank_command, schedule_command
from analytics import stats_command


def dispatch(store, history, parts):
    command = parts[0]
    if command == "ADD":
        return add_task(store, history, parts)
    if command == "UPDATE":
        return update_task(store, history, parts)
    if command == "DEL":
        return delete_task(store, history, parts)
    if command == "PROGRESS":
        return set_progress(store, history, parts)
    if command == "UNDO":
        return history.undo(store, parts)
    if command == "LIST":
        return list_tasks(store, parts)
    if command == "RANK":
        return rank_command(store, parts)
    if command == "SCHEDULE":
        return schedule_command(store, parts)
    if command == "STATS":
        return stats_command(store, parts)
    return "ERR UNKNOWN_CMD"


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        parts = tokenize(raw)
        if not parts:
            continue
        if parts[0] == "QUIT":
            if len(parts) == 1:
                break
            print("ERR ARGS")
            continue
        result = dispatch(store, history, parts)
        if result:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
