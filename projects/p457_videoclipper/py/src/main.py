import sys
import analytics
import mutations
import parser
import query
import ranking
import store
import history


def dispatch(book, tokens):
    if len(tokens) == 0:
        return True, []
    command = parser.command_name(tokens[0])
    if command == "ADD":
        if len(tokens) != 5:
            return True, ["ERR ARG"]
        return True, [mutations.add_clip(book, tokens[1], tokens[2], tokens[3], tokens[4])]
    if command == "TRIM":
        if len(tokens) != 4:
            return True, ["ERR ARG"]
        return True, [mutations.trim_clip(book, tokens[1], tokens[2], tokens[3])]
    if command == "DELETE":
        if len(tokens) != 2:
            return True, ["ERR ARG"]
        return True, [mutations.delete_clip(book, tokens[1])]
    if command == "UNDO":
        if len(tokens) != 2:
            return True, ["ERR ARG"]
        steps = parser.parse_int(tokens[1])
        if steps is None:
            return True, ["ERR ARG"]
        if history.undo(book, steps):
            return True, ["OK " + str(steps)]
        return True, ["ERR UNDO"]
    if command == "LIST":
        if len(tokens) != 3:
            return True, ["ERR ARG"]
        return True, query.list_clips(book, tokens[1], tokens[2])
    if command == "RANK":
        if len(tokens) != 2:
            return True, ["ERR ARG"]
        return True, ranking.ranked_lines(book, tokens[1])
    if command == "STATS":
        if len(tokens) != 1:
            return True, ["ERR ARG"]
        return True, [analytics.stats_line(book)]
    if command == "QUIT":
        if len(tokens) != 1:
            return True, ["ERR ARG"]
        return False, []
    return True, ["ERR CMD"]


def run(stream):
    book = store.Store()
    for raw_line in stream:
        tokens = parser.tokenize(raw_line)
        if len(tokens) == 0:
            continue
        alive, lines = dispatch(book, tokens)
        for line in lines:
            print(line)
        if not alive:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run(sys.stdin))
