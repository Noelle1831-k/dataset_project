"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, hist, tokens):
    command = tokens[0].upper()
    if command == "VAULT":
        return mutations.vault_new(st, hist, tokens)
    if command == "ADD":
        return mutations.add_entry(st, hist, tokens)
    if command == "EDIT":
        return mutations.edit_entry(st, hist, tokens)
    if command == "DEL":
        return mutations.delete_entry(st, hist, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return history.undo(st, hist)
    if command == "SEARCH":
        return query.search(st, tokens)
    if command == "RANK":
        return ranking.rank(st, tokens)
    if command == "STATS":
        return analytics.stats_line(st, tokens)
    if command == "GEN":
        return mutations.gen_password(st, tokens)
    return ["ERR CMD"]


def run(stream):
    st = store.Store()
    hist = history.History()
    for raw in stream:
        line = raw.strip()
        if line == "":
            continue
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        keyword = tokens[0].upper()
        if keyword == "QUIT" or keyword == "EOF":
            break
        for reply in dispatch(st, hist, tokens):
            print(reply)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
