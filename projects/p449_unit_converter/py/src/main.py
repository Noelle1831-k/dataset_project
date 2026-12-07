"""Command router and stdin->stdout engine loop."""

import sys

import analytics
import history as hist_mod
import mutations
import parser
import query
import store


def parse_count(tok, limit):
    value = parser.parse_int(tok)
    if value is None:
        return None
    if value < 0:
        return None
    if value > limit:
        return None
    return value


def handle_define(st, hist, toks):
    if len(toks) != 5:
        return "ERR ARG"
    name = parser.parse_name(toks[1])
    dim = parser.parse_dim(toks[2])
    if name is None or dim is None:
        return "ERR ARG"
    factor = parser.parse_int(toks[3])
    offset = parser.parse_int(toks[4])
    reply = mutations.define_unit(st, name, dim, factor, offset)
    if reply.startswith("OK "):
        rec = st.get(name)
        if rec is not None:
            hist.record_define(rec)
    return reply


def handle_remove(st, hist, toks):
    if len(toks) != 2:
        return "ERR ARG"
    name = parser.parse_name(toks[1])
    if name is None:
        return "ERR ARG"
    if not st.exists(name):
        return "ERR UNKNOWN_UNIT"
    if st.is_builtin(name):
        return "ERR BUILTIN"
    rec = st.get(name)
    reply = mutations.remove_unit(st, name)
    if rec is not None:
        hist.record_remove(rec)
    return reply


def handle_convert(st, hist, toks):
    if len(toks) != 4:
        return "ERR ARG"
    value = parser.parse_int(toks[1])
    src = parser.parse_name(toks[2])
    dst = parser.parse_name(toks[3])
    if value is None or src is None or dst is None:
        return "ERR ARG"
    out, err = mutations.convert_value(st, value, src, dst)
    if err is not None:
        return err
    hist.record_conv(src, dst, value, out)
    return "OK " + str(out)


def handle_batch(st, hist, toks):
    if len(toks) < 3:
        return "ERR ARG"
    src = parser.parse_name(toks[1])
    dst = parser.parse_name(toks[2])
    if src is None or dst is None:
        return "ERR ARG"
    values = []
    for tok in toks[3:]:
        value = parser.parse_int(tok)
        if value is None:
            return "ERR ARG"
        values.append(value)
    if len(values) > parser.BATCH_MAX:
        return "ERR TOO_MANY"
    results, err = mutations.batch_values(st, src, dst, values)
    if err is not None:
        return err
    parts = ["OK", str(len(results))]
    for out in results:
        parts.append(str(out))
    for index in range(len(values)):
        hist.record_conv(src, dst, values[index], results[index])
    return " ".join(parts)


def handle_history(hist, toks):
    if len(toks) != 2:
        return "ERR ARG"
    count = parse_count(toks[1], 1000)
    if count is None:
        return "ERR ARG"
    rows = hist.recent(count)
    parts = ["OK", str(len(rows))]
    for row in rows:
        parts.append("%s:%s:%d->%d" % (row["src"], row["dst"], row["value"], row["out"]))
    return " ".join(parts)


def handle_undo(st, hist, toks):
    if len(toks) != 2:
        return "ERR ARG"
    count = parse_count(toks[1], 1000)
    if count is None:
        return "ERR ARG"
    done = hist.undo(st, count)
    return "OK " + str(done)


def handle_list(st, toks):
    if len(toks) == 1:
        return query.list_units(st, None)
    if len(toks) != 2:
        return "ERR ARG"
    dim = parser.parse_dim(toks[1])
    if dim is None:
        return "ERR QUERY"
    return query.list_units(st, dim)


def handle_scan(st, toks):
    if len(toks) != 4:
        return "ERR ARG"
    dim = parser.parse_dim(toks[1])
    low = parser.parse_int(toks[2])
    high = parser.parse_int(toks[3])
    if dim is None or low is None or high is None:
        return "ERR QUERY"
    if low < 0 or high < low:
        return "ERR RANGE"
    hits = query.count_matches(st, dim, low, high)
    rows = query.scan_factor(st, dim, low, high)
    parts = ["OK", str(hits)]
    for rec in rows:
        parts.append("%s:%d" % (rec["name"], rec["factor"]))
    return " ".join(parts)


def handle_stats(st, hist, toks):
    if len(toks) == 1:
        return analytics.format_stats(st, hist)
    if len(toks) == 2 and toks[1] == "dims":
        return analytics.format_dim_report(st)
    return "ERR ARG"


def dispatch(st, hist, line):
    toks = parser.split_line(line)
    if len(toks) == 0:
        return None
    cmd = toks[0]
    if cmd == "QUIT":
        return "QUIT"
    if cmd == "DEFINE":
        return handle_define(st, hist, toks)
    if cmd == "REMOVE":
        return handle_remove(st, hist, toks)
    if cmd == "CONVERT":
        return handle_convert(st, hist, toks)
    if cmd == "BATCH":
        return handle_batch(st, hist, toks)
    if cmd == "HISTORY":
        return handle_history(hist, toks)
    if cmd == "UNDO":
        return handle_undo(st, hist, toks)
    if cmd == "LIST":
        return handle_list(st, toks)
    if cmd == "SCAN":
        return handle_scan(st, toks)
    if cmd == "STATS":
        return handle_stats(st, hist, toks)
    return "ERR SYNTAX"


def main():
    st = store.Store()
    hist = hist_mod.History()
    data = sys.stdin.read()
    lines = data.split("\n")
    for line in lines:
        try:
            reply = dispatch(st, hist, line)
        except Exception:
            reply = "ERR INTERNAL"
        if reply is None:
            continue
        if reply == "QUIT":
            return 0
        print(reply)
    return 0


if __name__ == "__main__":
    sys.exit(main())
