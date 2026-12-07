"""Command router and stdin/stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import parser
import store
import mutations
import history
import query
import ranking
import analytics


def fields(tail, count):
    """Read exactly 'count' tokens and reject any leftovers."""
    toks = []
    rest = tail
    step = 0
    while step < count:
        tok, rest = parser.take_token(rest)
        toks.append(tok)
        step += 1
    if rest.strip() != "":
        return None
    return toks


def handle_define(e, line):
    _, sid, tail = parser.split_args(line)
    if sid == "":
        return ["ERR SYNTAX"]
    f = fields(tail, 3)
    if f is None:
        return ["ERR SYNTAX"]
    ok_indent, indent = parser.parse_int(f[0])
    ok_width, maxwidth = parser.parse_int(f[1])
    if not ok_indent or not ok_width:
        return ["ERR SYNTAX"]
    ok, code = store.define_style(e, sid, indent, maxwidth, f[2])
    if not ok:
        return ["ERR " + code]
    return [f"OK DEFINE {sid} {indent} {maxwidth} {f[2]}"]


def handle_load(e, line):
    _, bid, tail = parser.split_args(line)
    if bid == "":
        return ["ERR SYNTAX"]
    f = fields(tail, 2)
    if f is None:
        return ["ERR SYNTAX"]
    ok, code = store.load_buffer(e, bid, f[0], f[1])
    if not ok:
        return ["ERR " + code]
    return [f"OK LOAD {bid} {f[0]} {f[1]}"]


def handle_append(e, line):
    _, bid, text = parser.split_args(line)
    if bid == "":
        return ["ERR SYNTAX"]
    ok, code, count = mutations.append_line(e, bid, text)
    if not ok:
        return ["ERR " + code]
    return [f"OK APPEND {bid} {count}"]


def handle_format(e, line):
    _, bid, rest = parser.split_args(line)
    if rest.strip() != "":
        return ["ERR SYNTAX"]
    ok, code, count, chars = mutations.format_buffer(e, bid)
    if not ok:
        return ["ERR " + code]
    return [f"OK FORMAT {bid} {count} {chars}"]


def handle_check(e, line):
    _, bid, rest = parser.split_args(line)
    if rest.strip() != "":
        return ["ERR SYNTAX"]
    b = store.get_buffer(e, bid)
    if b is None:
        return ["ERR NO_BUF"]
    style = store.style_of(e, b)
    if style is None:
        return ["ERR NO_STYLE"]
    found = analytics.issues(b, style)
    out = [f"CHECK {bid} {len(found)}"]
    for lineno, code in found:
        out.append(f"ISSUE {lineno} {code}")
    return out


def handle_undo(e, line):
    _, bid, tail = parser.split_args(line)
    if bid == "":
        return ["ERR SYNTAX"]
    n = 1
    if tail.strip() != "":
        f = fields(tail, 1)
        if f is None:
            return ["ERR SYNTAX"]
        okn, n = parser.parse_int(f[0])
        if not okn:
            return ["ERR SYNTAX"]
    ok, code, rev, count = history.undo(e, bid, n)
    if not ok:
        return ["ERR " + code]
    return [f"OK UNDO {bid} {rev} {count}"]


def handle_list(e, line):
    _, lang, tail = parser.split_args(line)
    if lang == "":
        return ["ERR SYNTAX"]
    f = fields(tail, 2)
    if f is None:
        return ["ERR SYNTAX"]
    okk, k = parser.parse_int(f[1])
    if not okk or k < 1 or k > 1000:
        return ["ERR RANGE"]
    if not query.valid_filter(lang):
        return ["ERR BAD_LANG"]
    if not ranking.valid_key(f[0]):
        return ["ERR BAD_KEY"]
    rows = analytics.build_rows(e, query.select_lang(e, lang))
    picked = ranking.top(rows, f[0], k)
    out = [f"LIST {len(picked)}"]
    for r in picked:
        b = r["buf"]
        out.append(f"BUF {b.bid} {b.lang} {b.sid} {r['lines']} {r['chars']} {r['issues']}")
    return out


def handle_stats(e, line):
    _, rest = parser.split_head(line)
    if rest != "":
        return ["ERR SYNTAX"]
    values = analytics.stats(e)
    return ["STATS " + " ".join(str(v) for v in values)]


def handle(e, line):
    head, _ = parser.split_head(line)
    cmd = head.upper()
    if cmd == "DEFINE":
        return handle_define(e, line)
    if cmd == "LOAD":
        return handle_load(e, line)
    if cmd == "APPEND":
        return handle_append(e, line)
    if cmd == "FORMAT":
        return handle_format(e, line)
    if cmd == "CHECK":
        return handle_check(e, line)
    if cmd == "UNDO":
        return handle_undo(e, line)
    if cmd == "LIST":
        return handle_list(e, line)
    if cmd == "STATS":
        return handle_stats(e, line)
    return ["ERR UNKNOWN_CMD"]


def run():
    engine = store.Engine()
    data = sys.stdin.read()
    for raw in data.split("\n"):
        line = raw.rstrip("\r")
        if line.strip() == "":
            continue
        if line.strip() == "QUIT":
            break
        for out in handle(engine, line):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(run())
