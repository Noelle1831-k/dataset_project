"""stdin/stdout command dispatcher."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import parser
import store
import history
import mutations
import query
import ranking
import analytics


def run(stream):
    data_store = store.Store()
    undo_stack = history.History()
    for raw in stream:
        command, args = parser.split_line(raw)
        if command == "":
            continue
        if command == "QUIT":
            break
        if command in ("ADD", "UPDATE", "DELETE"):
            if command == "ADD":
                print(mutations.add_record(data_store, undo_stack, args))
            elif command == "UPDATE":
                print(mutations.update_record(data_store, undo_stack, args))
            else:
                print(mutations.delete_record(data_store, undo_stack, args))
        elif command == "FORMAT":
            print(mutations.format_data(data_store, undo_stack, args))
        elif command == "QUERY":
            for line in query.query_records(data_store, args):
                print(line)
        elif command == "TOP":
            for line in ranking.rank_records(data_store, args):
                print(line)
        elif command == "STATS":
            if args:
                print("ERR ARGS")
            else:
                for line in analytics.stats_report(data_store):
                    print(line)
        elif command == "UNDO":
            if args:
                print("ERR ARGS")
            elif undo_stack.can_undo():
                undo_stack.undo(data_store)
                print("OK UNDO %d" % data_store.size())
            else:
                print("ERR EMPTY")
        else:
            print("ERR CMD")


if __name__ == "__main__":
    run(sys.stdin)
