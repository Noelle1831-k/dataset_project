"""Line-oriented dispatcher for the board game art studio."""

import sys

from analytics import stats_command
from history import History
from mutations import add_asset, update_asset, delete_asset, undo_commands
from query import query_assets
from ranking import rank_assets
from store import Store


def dispatch(store, history, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        return add_asset(store, history, args)
    if command == "UPDATE":
        return update_asset(store, history, args)
    if command == "DELETE":
        return delete_asset(store, history, args)
    if command == "UNDO":
        return undo_commands(store, history, args)
    if command == "QUERY":
        return query_assets(store, args)
    if command == "RANK":
        return rank_assets(store, args)
    if command == "STATS":
        return stats_command(store, args)
    return ["ERR CMD"]


def run_stream(text):
    store = Store()
    history = History()
    output = []
    for raw_line in text.splitlines():
        tokens = raw_line.split()
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            lines = dispatch(store, history, tokens)
        except Exception:
            lines = ["ERR ARG"]
        output.extend(lines)
    return output


def main():
    text = sys.stdin.read()
    for line in run_stream(text):
        print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
