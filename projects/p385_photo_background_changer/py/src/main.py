import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle_new(state, args):
    header = parser.parse_canvas_header(args)
    if isinstance(header, str):
        return ["ERR " + header]
    cid, w, h, bg = header
    if store.canvas_count(state) >= store.MAX_CANVASES:
        return ["ERR LIMIT"]
    if store.find_canvas(state, cid) is not None:
        return ["ERR EXISTS"]
    history.record(state, cid)
    store.add_canvas(state, cid, w, h, bg)
    return ["OK " + cid]


def handle_subject(state, args):
    rect = parser.parse_rect(args)
    if isinstance(rect, str):
        return ["ERR " + rect]
    cid, x, y, rw, rh = rect
    err = mutations.cmd_subject(state, cid, x, y, rw, rh)
    if err is not None:
        return ["ERR " + err]
    canvas = store.find_canvas(state, cid)
    return ["OK " + str(canvas["subject"])]


def handle_refine(state, args):
    plan = parser.parse_refine(args)
    if isinstance(plan, str):
        return ["ERR " + plan]
    cid, mode, steps = plan
    err = mutations.cmd_refine(state, cid, mode, steps)
    if err is not None:
        return ["ERR " + err]
    canvas = store.find_canvas(state, cid)
    return ["OK " + str(canvas["subject"])]


def handle_apply(state, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    cid = parser.parse_id(args[0])
    color = parser.parse_color(args[1])
    if cid is None or color is None:
        return ["ERR SYNTAX"]
    err = mutations.cmd_apply(state, cid, color)
    if err is not None:
        return ["ERR " + err]
    return ["OK " + cid + " " + color]


def handle_show(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    cid = parser.parse_id(args[0])
    if cid is None:
        return ["ERR SYNTAX"]
    return query.cmd_show(state, cid)


def handle_rank(state, args):
    plan = parser.parse_rank(args)
    if isinstance(plan, str):
        return ["ERR " + plan]
    limit, floor = plan
    return ranking.rank_lines(state, limit, floor)


def handle_drop(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    cid = parser.parse_id(args[0])
    if cid is None:
        return ["ERR SYNTAX"]
    err = mutations.cmd_drop(state, cid)
    if err is not None:
        return ["ERR " + err]
    return ["OK " + cid]


def handle_undo(state, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    cid, err = history.undo(state)
    if err is not None:
        return ["ERR " + err]
    return ["OK " + cid]


def dispatch(state, line):
    tokens = parser.split_line(line)
    if len(tokens) == 0:
        return []
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "QUIT":
        return ["__QUIT__"]
    if cmd == "NEW":
        return handle_new(state, args)
    if cmd == "SUBJECT":
        return handle_subject(state, args)
    if cmd == "REFINE":
        return handle_refine(state, args)
    if cmd == "APPLY":
        return handle_apply(state, args)
    if cmd == "SHOW":
        return handle_show(state, args)
    if cmd == "RANK":
        return handle_rank(state, args)
    if cmd == "DROP":
        return handle_drop(state, args)
    if cmd == "UNDO":
        return handle_undo(state, args)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR ARGS"]
        return [analytics.stats_line(state)]
    return ["ERR SYNTAX"]


def main():
    state = store.new_store()
    for line in sys.stdin:
        out = dispatch(state, line)
        if len(out) == 1 and out[0] == "__QUIT__":
            break
        for item in out:
            print(item)
    return 0


if __name__ == "__main__":
    sys.exit(main())
