"""State transitions for create, delete, update, tag and batch adjust."""

import history
import parser
import query
from store import Event


def do_add(store, parts):
    if len(parts) != 5:
        return "ERR SYNTAX"
    eid = parts[1]
    src = parts[2]
    if not parser.valid_id(eid) or not parser.valid_id(src):
        return "ERR ARG"
    pair = parser.parse_sev_conf(parts[3], parts[4])
    if pair is None:
        return "ERR ARG"
    if store.get(eid) is not None:
        return "ERR EXISTS"
    if store.total() >= store.limit:
        return "ERR LIMIT"
    store.add(Event(eid, src, pair[0], pair[1]))
    return "OK " + eid


def do_del(store, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    if store.get(parts[1]) is None:
        return "ERR NOENT"
    history.snapshot(store)
    store.remove(parts[1])
    return "OK " + parts[1]


def do_update(store, parts):
    if len(parts) != 4:
        return "ERR SYNTAX"
    ev = store.get(parts[1])
    if ev is None:
        return "ERR NOENT"
    pair = parser.parse_sev_conf(parts[2], parts[3])
    if pair is None:
        return "ERR ARG"
    history.snapshot(store)
    ev.sev = pair[0]
    ev.conf = pair[1]
    ev.bump()
    return "OK " + ev.eid


def do_tag(store, parts):
    if len(parts) != 3:
        return "ERR SYNTAX"
    ev = store.get(parts[1])
    if ev is None:
        return "ERR NOENT"
    tag = parts[2]
    if not parser.valid_tag(tag):
        return "ERR ARG"
    if tag not in ev.tags:
        ev.tags.append(tag)
    return "OK tags=%d" % len(ev.tags)


def do_batch(store, parts):
    if len(parts) != 4:
        return "ERR SYNTAX"
    mode = parts[1]
    src = parts[2]
    if mode not in ("rise", "fall"):
        return "ERR ARG"
    k = parser.parse_int(parts[3])
    if k is None or k <= 0:
        return "ERR ARG"
    if not parser.valid_id(src):
        return "ERR ARG"
    history.snapshot(store)
    changed = 0
    for ev in query.by_source(query.collect(store), src):
        if mode == "rise":
            conf = ev.conf + k
        else:
            conf = ev.conf - k
        if conf < 0:
            conf = 0
        if conf > 100:
            conf = 100
        if conf != ev.conf:
            ev.conf = conf
        ev.bump()
        changed += 1
    return "OK %d" % changed
