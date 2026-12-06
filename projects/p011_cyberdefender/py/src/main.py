"""CyberDefender CLI router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def do_rank(store, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    min_sev = parser.parse_range(parts[1], 1, 5)
    if min_sev is None:
        return "ERR ARG"
    rows = ranking.rank_rows(query.collect(store), min_sev)
    lines = ["RANK %d %d" % (min_sev, len(rows))]
    for score, eid in rows:
        lines.append("%s:%s" % (eid, analytics.fmt_hundredths(score)))
    return "\n".join(lines)


def do_score(store, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    ev = store.get(parts[1])
    if ev is None:
        return "ERR NOENT"
    counts = analytics.src_counts(query.collect(store))
    score = analytics.risk_hundredths(ev, counts)
    return "SCORE %s %s %s" % (ev.eid, analytics.fmt_hundredths(score), analytics.level_of(score))


def do_stats(store, parts):
    if len(parts) != 1:
        return "ERR SYNTAX"
    n, avg, high, low, uniq = analytics.aggregate(query.collect(store))
    return "STATS n=%d avg=%s max=%s min=%s src=%d" % (
        n, analytics.fmt_hundredths(avg), analytics.fmt_hundredths(high),
        analytics.fmt_hundredths(low), uniq,
    )


def run(store, line):
    parts = parser.tokenize(line)
    if not parts:
        return None
    cmd = parts[0]
    if cmd == "ADD":
        return mutations.do_add(store, parts)
    if cmd == "DEL":
        return mutations.do_del(store, parts)
    if cmd == "UPDATE":
        return mutations.do_update(store, parts)
    if cmd == "TAG":
        return mutations.do_tag(store, parts)
    if cmd == "RANK":
        return do_rank(store, parts)
    if cmd == "SCORE":
        return do_score(store, parts)
    if cmd == "BATCH":
        return mutations.do_batch(store, parts)
    if cmd == "UNDO":
        if len(parts) != 1:
            return "ERR SYNTAX"
        if not history.has_history(store):
            return "ERR EMPTY"
        size = history.restore(store)
        if size is None:
            return "ERR EMPTY"
        return "OK %d" % size
    if cmd == "STATS":
        return do_stats(store, parts)
    return "ERR SYNTAX"


def main():
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line == "QUIT":
            break
        result = run(store, line)
        if result is not None:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
