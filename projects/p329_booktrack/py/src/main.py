#!/usr/bin/env python3
"""BookTrack command dispatcher and stdin execution loop."""

import sys

import analytics
import history as history_module
import mutations
import query
from parser import ParseError, split_line
from store import Store


def execute(store, history, tokens, output):
    command = tokens[0].upper()
    if command == "ADD":
        output.extend(mutations.add_book(store, history, tokens))
    elif command == "LOG":
        output.extend(mutations.log_progress(store, history, tokens))
    elif command == "EDIT":
        output.extend(mutations.edit_book(store, history, tokens))
    elif command == "DEL":
        output.extend(mutations.delete_book(store, history, tokens))
    elif command == "LIST":
        output.extend(query.run_list(store, tokens))
    elif command == "STATS":
        output.extend(analytics.run_stats(store, history, tokens))
    elif command == "UNDO":
        if len(tokens) != 1:
            raise ParseError("ERR SYNTAX")
        output.extend(history_module.undo(store, history))
    else:
        raise ParseError("ERR SYNTAX")


def main():
    store = Store()
    history = history_module.History()
    for raw_line in sys.stdin:
        tokens = split_line(raw_line)
        if not tokens:
            continue
        if len(tokens) == 1 and tokens[0].upper() == "QUIT":
            break
        output = []
        try:
            execute(store, history, tokens, output)
        except ParseError as error:
            output = ["ERR %s" % error.code.replace("ERR ", "")]
        except Exception:
            output = ["ERR SYNTAX"]
        for line in output:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
