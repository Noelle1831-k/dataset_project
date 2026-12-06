"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store

MODES = ("plain", "hl")


def emit(lines):
    for line in lines:
        print(line)


def cmd_add(store, hist, line):
    head, body = parser.take_fields(line, 5)
    if len(head) < 5:
        return ["ERR SYNTAX"]
    _verb, sid, lang, tags, title = head
    if not parser.valid_id(sid):
        return ["ERR ID"]
    if not parser.valid_lang(lang):
        return ["ERR LANG"]
    payload, err = mutations.add(store, hist, sid, lang, tags, title, body)
    if err is not None:
        return ["ERR " + err]
    return ["OK ADD %s %d" % (payload["id"], payload["lines"])]


def cmd_update(store, hist, line):
    head, value = parser.take_fields(line, 3)
    if len(head) < 3:
        return ["ERR SYNTAX"]
    _verb, sid, field = head
    if not parser.valid_id(sid):
        return ["ERR ID"]
    payload, err = mutations.update(store, hist, sid, field, value)
    if err is not None:
        return ["ERR " + err]
    return ["OK UPDATE %s %s" % (payload["id"], payload["field"])]


def cmd_del(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    sid = tokens[1]
    if not parser.valid_id(sid):
        return ["ERR ID"]
    payload, err = mutations.delete(store, hist, sid)
    if err is not None:
        return ["ERR " + err]
    return ["OK DEL " + payload["id"]]


def cmd_undo(store, hist, tokens):
    count = 1
    if len(tokens) > 2:
        return ["ERR SYNTAX"]
    if len(tokens) == 2:
        parsed = parser.parse_int(tokens[1], 1, 256)
        if parsed is None:
            return ["ERR ARG"]
        count = parsed
    applied = hist.undo(store, count)
    return ["OK UNDO %d %d" % (applied, hist.size())]


def cmd_list(store, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    lang = tokens[1]
    if lang != "*" and not parser.valid_lang(lang):
        return ["ERR LANG"]
    rows = query.list_rows(store, lang)
    out = ["OK LIST %d" % len(rows)]
    for sid, code_lang, lines, tags, title in rows:
        out.append("%s|%s|%d|%s|%s" % (sid, code_lang, lines, tags, title))
    return out


def cmd_search(store, line):
    head, term = parser.take_fields(line, 1)
    if len(head) < 1 or not term:
        return ["ERR SYNTAX"]
    if len(term) > 40:
        return ["ERR ARG"]
    for ch in term:
        if ord(ch) < 32 or ord(ch) > 126:
            return ["ERR ARG"]
    rows = query.search_rows(store, term)
    out = ["OK SEARCH %d" % len(rows)]
    for sid, lang, title in rows:
        out.append("%s|%s|%s" % (sid, lang, title))
    return out


def cmd_stats(store, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    return ["OK STATS"] + analytics.report_lines(store)


def cmd_rank(store, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    k = parser.parse_int(tokens[1], 1, 512)
    if k is None:
        return ["ERR ARG"]
    by = tokens[2]
    if by not in ranking.METRICS:
        return ["ERR ARG"]
    rows = ranking.rank_rows(store, k, by)
    out = ["OK RANK %d" % len(rows)]
    for pos, sid, value in rows:
        out.append("%d|%s|%d" % (pos, sid, value))
    return out


def cmd_fmt(store, tokens):
    if len(tokens) != 4:
        return ["ERR SYNTAX"]
    sid = tokens[1]
    if not parser.valid_id(sid):
        return ["ERR ID"]
    snippet = store.get(sid)
    if snippet is None:
        return ["ERR NO_ID"]
    width = parser.parse_int(tokens[2], 0, 200)
    if width is None:
        return ["ERR ARG"]
    mode = tokens[3]
    if mode not in MODES:
        return ["ERR ARG"]
    lines = query.format_body(snippet, width, mode)
    out = ["OK FMT %s %d" % (sid, len(lines))]
    for idx in range(len(lines)):
        out.append("%d|%s" % (idx + 1, lines[idx]))
    return out


def dispatch(store, hist, line):
    tokens = parser.tokenize(line)
    verb = tokens[0].upper()
    if verb == "ADD":
        return cmd_add(store, hist, line)
    if verb == "UPDATE":
        return cmd_update(store, hist, line)
    if verb == "DEL":
        return cmd_del(store, hist, tokens)
    if verb == "UNDO":
        return cmd_undo(store, hist, tokens)
    if verb == "LIST":
        return cmd_list(store, tokens)
    if verb == "SEARCH":
        return cmd_search(store, line)
    if verb == "STATS":
        return cmd_stats(store, tokens)
    if verb == "RANK":
        return cmd_rank(store, tokens)
    if verb == "FMT":
        return cmd_fmt(store, tokens)
    return ["ERR UNKNOWN"]


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = line.split()
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        emit(dispatch(store, hist, line))
    return 0


if __name__ == "__main__":
    sys.exit(main())
