"""stdin -> stdout command router for the Code Efficiency Analyzer."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(tokens, table, journal):
    """Execute one tokenized command; unknown commands report ERR UNKNOWN."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        mutations.cmd_add(table, journal, args)
    elif command == "UPDATE":
        mutations.cmd_update(table, journal, args)
    elif command == "DEL":
        mutations.cmd_del(table, journal, args)
    elif command == "UNDO":
        mutations.cmd_undo(table, journal, args)
    elif command == "QUERY":
        query.cmd_query(table, args)
    elif command == "RANK":
        ranking.cmd_rank(table, args)
    elif command == "STATS":
        analytics.cmd_stats(table, args)
    else:
        print("ERR UNKNOWN")


def main():
    table = store.Store()
    journal = history.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        dispatch(tokens, table, journal)
    return 0


if __name__ == "__main__":
    sys.exit(main())
