"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
import history as history_mod
from store import Store

APPLY_KINDS = ("create", "move", "resize", "delete")


def apply_entry(state, entry):
    """Replay one journal entry in either direction."""
    if entry is None:
        return False
    ref = entry.after if entry.after is not None else entry.before
    if ref is None:
        return False
    tid = ref.tid
    if entry.after is None:
        state.drop_tile(tid)
        return True
    tile = entry.after.clone()
    state.tiles[tid] = tile
    if tid not in state.order:
        state.order.append(tid)
    return True


def handle_canvas(state, tokens):
    args = parser.parse_args(tokens, 1, len(tokens))
    if args is None or len(args) != 2:
        return "ERR ARG"
    code = mutations.do_canvas(state, args)
    return "OK" if code == "OK" else "ERR " + code


def handle_create(state, journal, tokens):
    if len(tokens) != 9:
        return "ERR ARG"
    args = parser.parse_args(tokens, 2, 9)
    if args is None:
        return "ERR ARG"
    if parser.parse_id(tokens[1]) is None:
        return "ERR ARG"
    tile_id = tokens[1]
    code = mutations.do_create(state, [tile_id] + args)
    if code != "OK":
        return "ERR " + code
    journal.record("create", None, mutations.snapshot(state, tile_id))
    return "OK"


def handle_move(state, journal, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    args = parser.parse_args(tokens, 2, 4)
    if args is None or parser.parse_id(tokens[1]) is None:
        return "ERR ARG"
    before = mutations.snapshot(state, tokens[1])
    code = mutations.do_move(state, [tokens[1]] + args)
    if code != "OK":
        return "ERR " + code
    journal.record("move", before, mutations.snapshot(state, tokens[1]))
    return "OK"


def handle_resize(state, journal, tokens):
    if len(tokens) != 5:
        return "ERR ARG"
    args = parser.parse_args(tokens, 2, 5)
    if args is None or parser.parse_id(tokens[1]) is None:
        return "ERR ARG"
    before = mutations.snapshot(state, tokens[1])
    code = mutations.do_resize(state, [tokens[1]] + args)
    if code != "OK":
        return "ERR " + code
    journal.record("resize", before, mutations.snapshot(state, tokens[1]))
    return "OK"


def handle_delete(state, journal, tokens):
    if len(tokens) != 2:
        return "ERR ARG"
    if parser.parse_id(tokens[1]) is None:
        return "ERR ARG"
    before = mutations.snapshot(state, tokens[1])
    code = mutations.do_delete(state, [tokens[1]])
    if code != "OK":
        return "ERR " + code
    journal.record("delete", before, None)
    return "OK"


def dispatch(state, journal, tokens):
    """Route one tokenized line; returns the list of output lines."""
    cmd = tokens[0]
    if cmd == "CANVAS":
        return [handle_canvas(state, tokens)]
    if cmd == "CREATE":
        return [handle_create(state, journal, tokens)]
    if cmd == "MOVE":
        return [handle_move(state, journal, tokens)]
    if cmd == "RESIZE":
        return [handle_resize(state, journal, tokens)]
    if cmd == "DELETE":
        return [handle_delete(state, journal, tokens)]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        entry = journal.take_undo()
        if entry is None:
            entry = journal.take_redo()
        if entry is None:
            return ["ERR EMPTY"]
        apply_entry(state, entry)
        return ["OK"]
    if cmd == "LIST":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return query.list_tiles(state)
    if cmd == "QUERY":
        if len(tokens) != 3:
            return ["ERR ARG"]
        args = parser.parse_args(tokens, 1, 3)
        if args is None:
            return ["ERR ARG"]
        return [query.query_point(state, args[0], args[1])]
    if cmd == "RANK":
        if len(tokens) != 2:
            return ["ERR ARG"]
        args = parser.parse_args(tokens, 1, 2)
        if args is None:
            return ["ERR ARG"]
        if args[0] < 0 or args[0] > 1000:
            return ["ERR RANGE"]
        return ranking.render_rank(state, args[0])
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return [analytics.stats_line(state)]
    return ["ERR CMD"]


def run_stream(stream):
    """Read all lines, emit output, honour QUIT and EOF."""
    state = Store()
    journal = history_mod.History()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(state, journal, tokens):
            print(line)
    return 0


def main(argv):
    if len(argv) > 1 and argv[1] == "--help":
        print("photo layout designer: stdin commands -> stdout records")
        return 0
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
