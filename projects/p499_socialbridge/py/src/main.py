"""SocialBridge command router and standard-input execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(store_obj, journal, tokens):
    command = tokens[0]
    if command == "PROFILE":
        if len(tokens) < 2:
            return "ERR ARGS"
        action = tokens[1]
        if action == "ADD":
            return mutations.add_profile(store_obj, journal, tokens[2:])
        if action == "UPDATE":
            return mutations.update_profile(store_obj, journal, tokens[2:])
        if action == "DEL":
            return mutations.delete_profile(store_obj, journal, tokens[2:])
        return "ERR ARGS"
    if command == "REQUEST":
        if len(tokens) < 2:
            return "ERR ARGS"
        action = tokens[1]
        if action == "NEW":
            return mutations.new_request(store_obj, journal, tokens[2:])
        if action == "RESPOND":
            return mutations.respond_request(store_obj, journal, tokens[2:])
        return "ERR ARGS"
    if command == "MSG":
        if len(tokens) < 2:
            return "ERR ARGS"
        if tokens[1] == "SEND":
            return mutations.send_message(store_obj, journal, tokens[2:])
        if tokens[1] == "INBOX":
            return query.run_inbox(store_obj, tokens[2:])
        return "ERR ARGS"
    if command == "SEARCH":
        return query.run_search(store_obj, tokens[1:])
    if command == "RANK":
        return ranking.run_rank(store_obj, tokens[1:])
    if command == "STATS":
        return analytics.run_stats(store_obj, tokens[1:])
    if command == "UNDO":
        if len(tokens) != 2:
            return "ERR ARGS"
        amount = parser.in_range(tokens[1], 1, 999)
        if amount is None:
            return "ERR ARGS"
        actual = history.undo(store_obj, journal, amount)
        return "OK UNDO " + str(actual)
    return "ERR UNKNOWN"


def main():
    state = store.create_store()
    journal = history.History()
    for raw in sys.stdin:
        stripped = raw.strip()
        if stripped == "EOF" or stripped == "QUIT":
            break
        tokens = parser.split_line(raw)
        if len(tokens) == 0:
            continue
        result = dispatch(state, journal, tokens)
        if result:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
