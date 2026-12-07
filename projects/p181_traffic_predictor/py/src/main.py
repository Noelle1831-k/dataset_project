"""stdin -> stdout command router and execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, hist, word, tokens):
    if not parser.known_command(word):
        return "ERR CMD"
    if not parser.check_arity(word, tokens):
        return "ERR ARG"
    if word == "ADD":
        return mutations.cmd_add(st, hist, tokens)
    if word == "OBS":
        return mutations.cmd_obs(st, hist, tokens)
    if word == "DEL":
        return mutations.cmd_del(st, hist, tokens)
    if word == "PREDICT":
        return ranking.cmd_predict(st, tokens)
    if word == "RANK":
        return ranking.cmd_rank(st, tokens)
    if word == "QUERY":
        return query.cmd_query(st, tokens)
    if word == "STATS":
        return analytics.cmd_stats(st, tokens)
    return mutations.cmd_undo(st, hist)


def run(stream):
    st = store.Store()
    hist = history.History()
    while True:
        line = stream.readline()
        if line == "":
            break
        if parser.is_blank(line):
            continue
        tokens = parser.split_line(line)
        word = tokens[0]
        if word == "QUIT":
            break
        print(dispatch(st, hist, word, tokens))
    return 0


def main():
    code = run(sys.stdin)
    sys.exit(code)


if __name__ == "__main__":
    main()
