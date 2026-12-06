"""Command dispatch for CyberDefender."""

import re

from algo import risk_score, src_counts, ranked, level_of, aggregate, apply_batch, base_weight
from models import Event, Store

TAG_RE = re.compile(r"^[a-z][a-z0-9_]{0,15}$")
ID_RE = re.compile(r"^[A-Za-z0-9_.\-]{1,32}$")


def fmt(x):
    if abs(x) < 1e-9:
        x = 0.0
    return "%.2f" % x


def parse_int(tok):
    try:
        return int(tok)
    except (ValueError, TypeError):
        return None


def run(store, line):
    parts = line.split()
    if not parts:
        return None
    cmd = parts[0]
    if cmd == "ADD":
        if len(parts) != 5:
            return "ERR SYNTAX"
        eid, src, sv, cf = parts[1], parts[2], parse_int(parts[3]), parse_int(parts[4])
        if not ID_RE.match(eid) or not ID_RE.match(src):
            return "ERR ARG"
        if sv is None or cf is None:
            return "ERR ARG"
        if sv < 1 or sv > 5 or cf < 0 or cf > 100:
            return "ERR ARG"
        if eid in store.events:
            return "ERR EXISTS"
        if store.total() >= store.limit:
            return "ERR LIMIT"
        store.add(Event(eid, src, sv, cf))
        return "OK " + eid
    if cmd == "DEL":
        if len(parts) != 2:
            return "ERR SYNTAX"
        if parts[1] not in store.events:
            return "ERR NOENT"
        store.snapshot()
        store.remove(parts[1])
        return "OK " + parts[1]
    if cmd == "UPDATE":
        if len(parts) != 4:
            return "ERR SYNTAX"
        ev = store.get(parts[1])
        if ev is None:
            return "ERR NOENT"
        sv = parse_int(parts[2])
        cf = parse_int(parts[3])
        if sv is None or cf is None or sv < 1 or sv > 5 or cf < 0 or cf > 100:
            return "ERR ARG"
        store.snapshot()
        ev.sev = sv
        ev.conf = cf
        ev.bump()
        return "OK " + ev.eid
    if cmd == "TAG":
        if len(parts) != 3:
            return "ERR SYNTAX"
        ev = store.get(parts[1])
        if ev is None:
            return "ERR NOENT"
        if not TAG_RE.match(parts[2]):
            return "ERR ARG"
        if parts[2] not in ev.tags:
            ev.tags.append(parts[2])
        return "OK tags=%d" % len(ev.tags)
    if cmd == "RANK":
        if len(parts) != 2:
            return "ERR SYNTAX"
        ms = parse_int(parts[1])
        if ms is None or ms < 1 or ms > 5:
            return "ERR ARG"
        evs = [store.events[e] for e in store.order]
        rows = ranked(evs, ms)
        out = ["RANK %d %d" % (ms, len(rows))]
        for sc, eid in rows:
            out.append("%s:%s" % (eid, fmt(sc)))
        return "\n".join(out)
    if cmd == "SCORE":
        if len(parts) != 2:
            return "ERR SYNTAX"
        ev = store.get(parts[1])
        if ev is None:
            return "ERR NOENT"
        evs = [store.events[e] for e in store.order]
        sc = risk_score(ev, src_counts(evs))
        return "SCORE %s %s %s" % (ev.eid, fmt(sc), level_of(sc))
    if cmd == "BATCH":
        if len(parts) != 4:
            return "ERR SYNTAX"
        mode = parts[1]
        k = parse_int(parts[3])
        if mode not in ("rise", "fall"):
            return "ERR ARG"
        if k is None or k <= 0:
            return "ERR ARG"
        if not ID_RE.match(parts[2]):
            return "ERR ARG"
        store.snapshot()
        evs = [store.events[e] for e in store.order]
        n = apply_batch(evs, mode, parts[2], k)
        return "OK %d" % n
    if cmd == "UNDO":
        if len(parts) != 1:
            return "ERR SYNTAX"
        n = store.restore()
        if n is None:
            return "ERR EMPTY"
        return "OK %d" % n
    if cmd == "STATS":
        if len(parts) != 1:
            return "ERR SYNTAX"
        evs = [store.events[e] for e in store.order]
        n, avg, hi, lo, sk = aggregate(evs)
        return "STATS n=%d avg=%s max=%s min=%s src=%d" % (n, fmt(avg), fmt(hi), fmt(lo), sk)
    return "ERR SYNTAX"
