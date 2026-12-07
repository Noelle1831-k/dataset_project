import sys

from parser import tokenize_line, parse_uint, valid_kind
from store import new_state, reset_state
from mutations import dispatch_mutation
from history import undo
from query import list_lines
from ranking import top_k
from analytics import stats_lines


def handle_init(state, tokens):
    values = []
    for index in range(1, 4):
        if index >= len(tokens):
            return "ERR BAD_ARGS"
        value = parse_uint(tokens[index], 0, 1000000)
        if value is None:
            return "ERR BAD_NUM"
        values.append(value)
    if len(tokens) != 4:
        return "ERR BAD_ARGS"
    reset_state(state, values[0], values[1], values[2])
    return "OK INIT"


def handle_list(state, tokens):
    include_all = False
    if len(tokens) > 1:
        if len(tokens) == 2 and tokens[1].upper() == "ALL":
            include_all = True
        else:
            return "ERR BAD_ARGS"
    lines = list_lines(state, include_all)
    for line in lines:
        print(line)
    return None


def handle_rank(state, tokens):
    if len(tokens) != 2:
        return "ERR BAD_ARGS"
    k = parse_uint(tokens[1], 1, 100)
    if k is None:
        return "ERR BAD_NUM"
    for line in top_k(state, k):
        print(line)
    return None


def handle(state, line):
    tokens = tokenize_line(line)
    if not tokens:
        return None
    verb = tokens[0].upper()
    if verb == "QUIT":
        return "QUIT"
    if verb == "INIT":
        return handle_init(state, tokens)
    if not state["init"]:
        return "ERR NO_INIT"
    if verb in ("BUILD", "UPGRADE", "RAZE", "STEP"):
        expected = 2
        if verb == "BUILD":
            expected = 3
        if len(tokens) != expected:
            return "ERR BAD_ARGS"
        return dispatch_mutation(state, verb, tokens)
    if verb == "UNDO":
        if len(tokens) != 1:
            return "ERR BAD_ARGS"
        return undo(state)
    if verb == "LIST":
        return handle_list(state, tokens)
    if verb == "RANK":
        return handle_rank(state, tokens)
    if verb == "STATS":
        if len(tokens) != 1:
            return "ERR BAD_ARGS"
        for line in stats_lines(state):
            print(line)
        return None
    return "ERR UNKNOWN"


def run():
    state = new_state()
    for raw in sys.stdin:
        result = handle(state, raw)
        if result == "QUIT":
            break
        if result is not None:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(run())
