"""stdin -> stdout command dispatcher for the deterministic tile placer."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, tokens):
    """Route one tokenized line, returning None when the session must end."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "INIT":
        return st.cmd_init(args)
    if command == "QUIT":
        return None
    if st.n_players == 0:
        return "ERR NO_INIT"
    if command == "PLACE":
        return mutations.cmd_place(st, args)
    elif command == "REMOVE":
        return mutations.cmd_remove(st, args)
    elif command == "PATTERN":
        return ranking.cmd_pattern(st, args)
    elif command == "UNDO":
        return history.cmd_undo(st, args)
    elif command == "QUERY":
        return query.cmd_query(st, args)
    elif command == "RANK":
        return ranking.cmd_rank(st, args)
    elif command == "STATS":
        return analytics.cmd_stats(st, args)
    elif command == "STATE":
        return query.cmd_state(st, args)
    return "ERR UNKNOWN_CMD"


def run(text):
    """Execute the whole input transcript and collect the output lines."""
    st = store.Store()
    out = []
    lines = text.split("\n")
    index = 0
    while index < len(lines):
        tokens = parser.tokenize(lines[index])
        index += 1
        if not tokens:
            continue
        result = dispatch(st, tokens)
        if result is None:
            break
        for piece in result.split("\n"):
            out.append(piece)
    return out


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)


if __name__ == "__main__":
    main()
