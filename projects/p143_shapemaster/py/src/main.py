"""ShapeMaster CLI router: stdin line protocol to stdout."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, tokens):
    cmd = tokens[0]
    rest = tokens[1:]
    if cmd == "ADD":
        return mutations.op_add(state, rest)
    if cmd == "MOVE":
        return mutations.op_move(state, rest)
    if cmd == "STYLE":
        return mutations.op_style(state, rest)
    if cmd == "GROUP":
        return mutations.op_group(state, rest)
    if cmd == "DEL":
        return mutations.op_delete(state, rest)
    if cmd == "ALIGN":
        return mutations.op_align(state, rest)
    if cmd == "LIST":
        return query.cmd_list(state, rest)
    if cmd == "RANK":
        return ranking.cmd_rank(state, rest)
    if cmd == "STATS":
        return analytics.cmd_stats(state, rest)
    if cmd == "UNDO":
        if len(rest) != 0:
            return "ERR SYNTAX"
        remaining = history.undo(state)
        if remaining < 0:
            return "ERR NO_UNDO"
        return "OK UNDO %d" % remaining
    return "ERR CMD"


def run(lines):
    state = store.init_state()
    outputs = []
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        result = dispatch(state, tokens)
        if result != "":
            outputs.append(result)
    return outputs


def main():
    text = sys.stdin.read()
    outputs = run(text.splitlines())
    for block in outputs:
        print(block)


if __name__ == "__main__":
    main()
