"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import parser as par
from analytics import format_stats
from history import History
from mutations import add_scale, del_scale, play_scale, transpose_scale
from query import list_scales
from ranking import top_k
from store import Store


def require_arity(tokens, expected):
    """Exact argument count, including the command token itself."""
    return len(tokens) == expected + 1


def bounded_int(token, low, high):
    """Parse an integer and confine it to an inclusive range."""
    value = par.parse_int(token)
    if value is None:
        return None, "ERR ARG"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def handle_add(store, history, tokens):
    if not require_arity(tokens, 4):
        return ["ERR SYNTAX"]
    sid, name, root_tok, deg_tok = tokens[1], tokens[2], tokens[3], tokens[4]
    if not par.is_ident(sid, 8):
        return ["ERR ARG"]
    if not par.is_ident(name, 12):
        return ["ERR ARG"]
    root, err = bounded_int(root_tok, 0, 11)
    if err is not None:
        return [err]
    degrees = par.parse_degrees(deg_tok)
    if degrees is None:
        return ["ERR ARG"]
    if not par.check_degrees(degrees):
        return ["ERR RANGE"]
    ok, text, record = add_scale(store, sid, name, root, degrees)
    if ok:
        history.push(record)
    return [text]


def handle_del(store, history, tokens):
    if not require_arity(tokens, 1):
        return ["ERR SYNTAX"]
    if not par.is_ident(tokens[1], 8):
        return ["ERR ARG"]
    ok, text, record = del_scale(store, tokens[1])
    if ok:
        history.push(record)
    return [text]


def handle_transpose(store, history, tokens):
    if not require_arity(tokens, 2):
        return ["ERR SYNTAX"]
    if not par.is_ident(tokens[1], 8):
        return ["ERR ARG"]
    delta, err = bounded_int(tokens[2], -11, 11)
    if err is not None:
        return [err]
    ok, text, record = transpose_scale(store, tokens[1], delta)
    if ok:
        history.push(record)
    return [text]


def handle_play(store, history, tokens):
    if not require_arity(tokens, 2):
        return ["ERR SYNTAX"]
    if not par.is_ident(tokens[1], 8):
        return ["ERR ARG"]
    n, err = bounded_int(tokens[2], 1, 32)
    if err is not None:
        return [err]
    ok, text, record = play_scale(store, tokens[1], n)
    if ok:
        history.push(record)
    return [text]


def handle_list(store, tokens):
    if not require_arity(tokens, 2):
        return ["ERR SYNTAX"]
    low, err = bounded_int(tokens[1], 3, 8)
    if err is not None:
        return [err]
    high, err = bounded_int(tokens[2], 3, 8)
    if err is not None:
        return [err]
    if low > high:
        return ["ERR RANGE"]
    _count, lines = list_scales(store, low, high)
    return lines


def handle_top(store, tokens):
    if not require_arity(tokens, 1):
        return ["ERR SYNTAX"]
    k, err = bounded_int(tokens[1], 1, 10)
    if err is not None:
        return [err]
    _count, lines = top_k(store, k)
    return lines


def handle_undo(store, history, tokens):
    if not require_arity(tokens, 1):
        return ["ERR SYNTAX"]
    steps, err = bounded_int(tokens[1], 1, 64)
    if err is not None:
        return [err]
    applied = history.undo(store, steps)
    return ["UNDO " + str(applied) + " " + str(history.depth())]


ROUTER = {
    "ADD": handle_add,
    "DEL": handle_del,
    "TRANSPOSE": handle_transpose,
    "PLAY": handle_play,
    "LIST": handle_list,
    "TOP": handle_top,
    "UNDO": handle_undo,
}


def dispatch(store, history, tokens):
    """Returns (output lines, quit flag)."""
    cmd = tokens[0]
    if cmd == "QUIT":
        return [], True
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"], False
        return [format_stats(store)], False
    handler = ROUTER.get(cmd)
    if handler is None:
        return ["ERR UNKNOWN_CMD"], False
    if cmd in ("LIST", "TOP"):
        return handler(store, tokens), False
    return handler(store, history, tokens), False


def run_stream(reader):
    store = Store()
    history = History()
    for raw in reader:
        tokens = par.tokenize(raw)
        if not tokens:
            continue
        lines, done = dispatch(store, history, tokens)
        for line in lines:
            print(line)
        if done:
            return 0
    return 0


def main():
    code = run_stream(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
