import sys

from parser import split_line, parse_int
from store import Store
from mutations import add_asset, scan_asset, verify_asset, update_asset, delete_asset
from history import undo
from query import report_range
from ranking import report_top
from analytics import report_stats, report_alerts


def dispatch(tokens, store, history):
    command = tokens[0]
    if command == "ADD":
        return [add_asset(store, history, tokens[1:])]
    if command == "SCAN":
        return [scan_asset(store, history, tokens[1:])]
    if command == "VERIFY":
        return [verify_asset(store, history, tokens[1:])]
    if command == "UPDATE":
        return [update_asset(store, history, tokens[1:])]
    if command == "DELETE":
        return [delete_asset(store, history, tokens[1:])]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return [undo(history, store)]
    if command == "REPORT":
        if len(tokens) < 2:
            return ["ERR ARG"]
        mode = tokens[1]
        if mode == "STATS":
            return report_stats(store, tokens[2:])
        if mode == "TOP":
            return report_top(store, tokens[2:])
        if mode == "RANGE":
            return report_range(store, tokens[2:])
        if mode == "ALERTS":
            return report_alerts(store, tokens[2:])
        return ["ERR ARG"]
    return ["ERR CMD"]


def run_engine(stdin):
    store = Store()
    history = []
    for raw_line in stdin:
        tokens = split_line(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "EOF" or tokens[0] == "QUIT":
            if len(tokens) == 1:
                return
            print("ERR ARG")
            continue
        for line in dispatch(tokens, store, history):
            print(line)


def main():
    run_engine(sys.stdin)


if __name__ == "__main__":
    main()
