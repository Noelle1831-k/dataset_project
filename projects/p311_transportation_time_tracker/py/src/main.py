import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle_rank(data, toks):
    if len(toks) != 3:
        return "ERR ARGS"
    code, mode = parser.mode_or_all(toks[1])
    if code is not None:
        return "ERR " + code
    code, k = parser.parse_int(toks[2], 0, 1000)
    if code is not None:
        return "ERR " + code
    picked = query.select(data.all_records(), mode)
    return ranking.format_rank(ranking.rank(picked, k))


def handle_stats(data, toks):
    if len(toks) != 2:
        return "ERR ARGS"
    code, mode = parser.mode_or_all(toks[1])
    if code is not None:
        return "ERR " + code
    picked = query.select(data.all_records(), mode)
    return analytics.format_stats(picked)


def dispatch(toks, data, hist):
    cmd = parser.cmd_word(toks[0])
    if cmd == "ADD":
        return mutations.handle_add(data, hist, toks)
    if cmd == "UPD":
        return mutations.handle_upd(data, hist, toks)
    if cmd == "DEL":
        return mutations.handle_del(data, hist, toks)
    if cmd == "DONE":
        return mutations.handle_done(data, hist, toks)
    if cmd == "UNDO":
        if len(toks) != 1:
            return "ERR ARGS"
        ok, left = hist.undo(data)
        if not ok:
            return "ERR EMPTY"
        return "OK %d" % left
    if cmd == "RANK":
        return handle_rank(data, toks)
    if cmd == "STATS":
        return handle_stats(data, toks)
    return "ERR CMD"


def run(text):
    data = store.Store()
    hist = history.History()
    lines = []
    for raw in text.split("\n"):
        toks = parser.tokenize(raw)
        if len(toks) == 0:
            continue
        word = parser.cmd_word(toks[0])
        if word == "QUIT" and len(toks) == 1:
            break
        lines.append(dispatch(toks, data, hist))
    return "\n".join(lines)


def main():
    text = sys.stdin.read()
    result = run(text)
    if result:
        print(result)


if __name__ == "__main__":
    main()
