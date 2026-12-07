"""stdin -> stdout dispatcher for the City Traffic Manager engine."""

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


def dispatch(city, recorder, line):
    """Map one raw input line to zero or more response lines (None = halt)."""
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return []
    verb = tokens[0]
    if verb == "QUIT" or verb == "EOF":
        return None
    if verb == "INIT":
        return mutations.cmd_init(city, tokens)
    if not city.initialized:
        return ["ERR SYNTAX"]
    if verb == "ADD":
        return mutations.cmd_add(city, tokens, recorder)
    if verb == "DROP":
        return mutations.cmd_drop(city, tokens, recorder)
    if verb == "SIGNAL":
        return mutations.cmd_signal(city, tokens, recorder)
    if verb == "STEP":
        return mutations.cmd_step(city, tokens, recorder)
    if verb == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        kind = recorder.undo(city)
        if kind is None:
            return ["ERR UNDO"]
        return ["UNDO %s" % kind]
    if verb == "QUERY":
        return query.cmd_query(city, tokens)
    if verb == "RANK":
        return ranking.cmd_rank(city, tokens)
    if verb == "STATS":
        return analytics.cmd_stats(city, tokens)
    return ["ERR SYNTAX"]


def run(text):
    """Execute a whole script; returns the response lines in order."""
    city = store.City()
    recorder = history.Recorder()
    output = []
    for line in text.splitlines():
        reply = dispatch(city, recorder, line)
        if reply is None:
            break
        output.extend(reply)
    return output


def main():
    lines = run(sys.stdin.read())
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
