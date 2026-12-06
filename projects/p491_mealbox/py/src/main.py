"""MealBox command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, toks):
    """Map one tokenized command onto zero or more output lines."""
    cmd = toks[0]
    if cmd == "DISH":
        code = mutations.add_dish(state, toks)
        if code is None:
            return ["OK DISH %d" % parser.parse_int(toks[1])]
        return ["ERR " + code]
    if cmd == "BOX":
        code = mutations.add_box(state, toks)
        if code is None:
            return ["OK BOX %d" % parser.parse_int(toks[1])]
        return ["ERR " + code]
    if cmd == "PICK" or cmd == "DROP":
        if cmd == "PICK":
            code = mutations.pick_dish(state, toks)
        else:
            code = mutations.drop_dish(state, toks)
        if code is not None:
            return ["ERR " + code]
        box = store.find_box(state, parser.parse_int(toks[1]))
        return ["OK %s %d %d %d" % (cmd, box["id"], parser.parse_int(toks[2]),
                                    len(box["picks"]))]
    if cmd == "CONFIRM":
        code = mutations.confirm_box(state, toks)
        if code is not None:
            return ["ERR " + code]
        box = store.find_box(state, parser.parse_int(toks[1]))
        discount = box["subtotal"] - box["total"]
        return ["OK CONFIRM %d subtotal=%d discount=%d total=%d prep=%d slot=%d" % (
            box["id"], box["subtotal"], discount, box["total"],
            box["prep"], box["slot"])]
    if cmd == "CANCEL":
        code = mutations.cancel_box(state, toks)
        if code is None:
            return ["OK CANCEL %d" % parser.parse_int(toks[1])]
        return ["ERR " + code]
    if cmd == "UNDO":
        if len(toks) != 1:
            return ["ERR ARGS"]
        kind = history.undo_last(state)
        if kind is None:
            return ["ERR NOUNDO"]
        return ["OK UNDO " + kind]
    if cmd == "LIST":
        if len(toks) != 2:
            return ["ERR ARGS"]
        status = query.resolve_status(toks[1])
        if status is None:
            return ["ERR ARGS"]
        rows = query.list_rows(state, status)
        if len(rows) == 0:
            return ["EMPTY"]
        return rows
    if cmd == "RANK":
        if len(toks) != 2:
            return ["ERR ARGS"]
        limit = parser.parse_int(toks[1])
        if limit is None:
            return ["ERR ARGS"]
        if limit < ranking.RANK_MIN or limit > ranking.RANK_MAX:
            return ["ERR RANGE"]
        rows = ranking.rank_confirmed(state, limit)
        if len(rows) == 0:
            return ["EMPTY"]
        return rows
    if cmd == "STATS":
        if len(toks) != 1:
            return ["ERR ARGS"]
        return analytics.summary_lines(state)
    return ["ERR CMD"]


def run(lines):
    state = store.init_state()
    out = []
    for raw in lines:
        toks = parser.parse_command(raw)
        if len(toks) == 0:
            continue
        if toks[0] == "QUIT":
            break
        out.extend(dispatch(state, toks))
    return out


def main():
    data = sys.stdin.read()
    out = run(data.splitlines())
    for line in out:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
