"""Command router and stdin -> stdout execution loop."""

import sys

import parser as pr
import store as st
import mutations as mu
import history as hi
import query as qu
import ranking as rk
import analytics as an


def run_command(tokens, state):
    store = state["store"]
    history = state["history"]
    cmd = tokens[0]
    if not pr.is_command_word(cmd):
        return [pr.fail("CMD")]

    if cmd == "FRAME":
        if not pr.wanted_arity(tokens, 7):
            return [pr.fail("ARGS")]
        width, ok = pr.parse_ranged(tokens[4], 1, 9999)
        if not ok:
            return [pr.fail("RANGE")]
        height, ok = pr.parse_ranged(tokens[5], 1, 9999)
        if not ok:
            return [pr.fail("RANGE")]
        rating, ok = pr.parse_ranged(tokens[6], 0, 10000)
        if not ok:
            return [pr.fail("RANGE")]
        return [mu.add_frame(store, history, tokens[1], tokens[2], tokens[3], width, height, rating)]

    if cmd == "CATEGORY":
        if not pr.wanted_arity(tokens, 3):
            return [pr.fail("ARGS")]
        return [mu.add_category(store, history, tokens[1], tokens[2])]

    if cmd == "TAG":
        if not pr.wanted_arity(tokens, 3):
            return [pr.fail("ARGS")]
        return [mu.add_tag(store, history, tokens[1], tokens[2])]

    if cmd == "UPDATE":
        if not pr.wanted_arity(tokens, 3):
            return [pr.fail("ARGS")]
        rating, ok = pr.parse_ranged(tokens[2], 0, 10000)
        if not ok:
            return [pr.fail("RANGE")]
        return [mu.update_rating(store, history, tokens[1], rating)]

    if cmd == "DELETE":
        if not pr.wanted_arity(tokens, 2):
            return [pr.fail("ARGS")]
        return [mu.delete_frame(store, history, tokens[1])]

    if cmd == "SEARCH":
        if not pr.wanted_arity(tokens, 4):
            return [pr.fail("ARGS")]
        floor, ok = pr.parse_ranged(tokens[2], 0, 10000)
        if not ok:
            return [pr.fail("RANGE")]
        head, lines = qu.search(store, tokens[1], floor, tokens[3])
        return [head] + lines

    if cmd == "APPLY":
        if not pr.wanted_arity(tokens, 3):
            return [pr.fail("ARGS")]
        return [mu.apply_frame(store, history, tokens[1], tokens[2])]

    if cmd == "RANK":
        if not pr.wanted_arity(tokens, 2):
            return [pr.fail("ARGS")]
        k, ok = pr.parse_int(tokens[1])
        if not ok:
            return [pr.fail("RANGE")]
        head, lines = rk.rank(store, k)
        return [head] + lines

    if cmd == "STATS":
        if not pr.wanted_arity(tokens, 1):
            return [pr.fail("ARGS")]
        line, detail = an.stats(store)
        return [line, detail]

    if cmd == "HISTORY":
        if not pr.wanted_arity(tokens, 1):
            return [pr.fail("ARGS")]
        head, lines = hi.render(history, 64)
        return [head] + lines

    if cmd == "UNDO":
        if not pr.wanted_arity(tokens, 1):
            return [pr.fail("ARGS")]
        return [mu.undo_last(store, history)]

    if cmd == "CATLIST":
        if not pr.wanted_arity(tokens, 2):
            return [pr.fail("ARGS")]
        head, lines = qu.by_category(store, tokens[1])
        return [head] + lines

    if cmd == "TAGSCAN":
        if not pr.wanted_arity(tokens, 2):
            return [pr.fail("ARGS")]
        head, lines = qu.tag_scan(store, tokens[1])
        return [head] + lines

    if cmd == "PHOTO":
        if not pr.wanted_arity(tokens, 2):
            return [pr.fail("ARGS")]
        return [qu.photo_lookup(store, tokens[1])]

    return [pr.fail("CMD")]


def main():
    state = {"store": st.Store(), "history": hi.History()}
    data = sys.stdin.read()
    for raw in data.split("\n"):
        tokens = pr.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in run_command(tokens, state):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
