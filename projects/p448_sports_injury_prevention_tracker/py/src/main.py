"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, hist, tokens):
    command = parser.command_of(tokens)
    if command == "ATHLETE":
        return mutations.create_athlete(state, hist, tokens)
    if command == "EXERCISE":
        return mutations.create_exercise(state, hist, tokens)
    if command == "INJURY":
        return mutations.log_injury(state, hist, tokens)
    if command == "PROGRESS":
        return mutations.update_progress(state, hist, tokens)
    if command == "ROUTINE":
        return mutations.plan_routine(state, hist, tokens)
    if command == "STATUS":
        return query.status_line(state, tokens)
    if command == "LIST":
        return query.list_athletes(state, tokens)
    if command == "RANK":
        return ranking.rank_line(state, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR ARG"
        return analytics.stats_line(state)
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARG"
        undone = history.undo(state, hist)
        if undone is None:
            return "ERR NOHIST"
        return "OK UNDO " + undone
    return "ERR CMD"


def run(lines):
    state = store.Store()
    hist = history.History()
    output = []
    for line in lines:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if parser.command_of(tokens) == "QUIT":
            if len(tokens) != 1:
                output.append("ERR ARG")
                continue
            break
        output.append(dispatch(state, hist, tokens))
    return output


def main():
    lines = sys.stdin.read().splitlines()
    for line in run(lines):
        print(line)


if __name__ == "__main__":
    main()
