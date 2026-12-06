"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import split_tokens, upper_word, valid_name, parse_int
from store import new_match, sport_index, team_index


def init_command(tokens, match):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    sport = sport_index(upper_word(tokens[1]))
    if sport < 0:
        return ["ERR SPORT"]
    home = tokens[2]
    away = tokens[3]
    if not valid_name(home) or not valid_name(away) or home == away:
        return ["ERR TEAM"]
    if match["init"]:
        return ["ERR REINIT"]
    match["init"] = True
    match["sport"] = sport
    match["teams"] = [home, away]
    return ["OK INIT %s %s %s" % (upper_word(tokens[1]), home, away)]


def dispatch(tokens, match, stack):
    cmd = upper_word(tokens[0])
    if cmd == "INIT":
        return init_command(tokens, match)
    if cmd == "SCORE" or cmd == "FOUL":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) != 4:
            return ["ERR ARGS"]
        if cmd == "SCORE":
            lines, record = mutations.do_score(match, tokens[1], tokens[2], tokens[3])
        else:
            lines, record = mutations.do_foul(match, tokens[1], tokens[2], tokens[3])
        if record is not None:
            history.push(stack, record)
        return lines
    if cmd == "UNDO":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return history.undo(match, stack)
    if cmd == "STATE":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return query.state_lines(match, history.depth(stack))
    if cmd == "TEAM":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) != 2:
            return ["ERR ARGS"]
        return query.team_lines(match, tokens[1])
    if cmd == "RANK":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) > 2:
            return ["ERR ARGS"]
        text = tokens[1] if len(tokens) == 2 else "5"
        return ranking.rank_lines(match, text)
    if cmd == "STATS":
        if not match["init"]:
            return ["ERR NOINIT"]
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return analytics.stats_lines(match)
    return ["ERR CMD"]


def main():
    match = new_match()
    stack = []
    for line in sys.stdin:
        tokens = split_tokens(line)
        if len(tokens) == 0:
            continue
        if upper_word(tokens[0]) == "QUIT":
            break
        for row in dispatch(tokens, match, stack):
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
