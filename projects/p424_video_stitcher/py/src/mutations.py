"""Create/update/delete/move state transitions with invariant checks."""

from parser import parse_clip_record, parse_uint, parse_dur, parse_tier, parse_trans, is_ident, err
from store import Store, make_clip, base_of


def cmd_add(store, hist, args):
    if len(args) != 5:
        return err("ARGS")
    record = parse_clip_record(args)
    if isinstance(record, str):
        return err(record)
    cid, src, dur, tier, trans = record
    if store.has(cid):
        return err("DUP")
    hist.push(store.snapshot(), "ADD", cid)
    pos = store.add(make_clip(cid, src, dur, tier, trans))
    return "OK %s %d" % (cid, pos)


def cmd_import(store, hist, args):
    if len(args) < 1:
        return err("ARGS")
    count = parse_uint(args[0], 0, 1000)
    if count is None:
        return err("NUM")
    body = args[1:]
    if len(body) != count * 5:
        return err("ARGS")
    pending = []
    seen = set()
    for i in range(count):
        off = i * 5
        record = parse_clip_record(body[off:off + 5])
        if isinstance(record, str):
            return err(record)
        cid = record[0]
        if store.has(cid) or cid in seen:
            return err("DUP")
        seen.add(cid)
        pending.append(record)
    hist.push(store.snapshot(), "IMPORT", str(count))
    total = 0
    for record in pending:
        cid, src, dur, tier, trans = record
        store.add(make_clip(cid, src, dur, tier, trans))
        total += dur
    return "OK %d %d" % (count, total)


def cmd_set(store, hist, args):
    if len(args) != 3:
        return err("ARGS")
    cid, field, raw = args
    if not is_ident(cid):
        return err("NUM")
    if not store.has(cid):
        return err("NOTFOUND")
    if field == "dur":
        value = parse_dur(raw)
    elif field == "tier":
        value = parse_tier(raw)
    elif field == "trans":
        value = parse_trans(raw)
    else:
        return err("DOMAIN")
    if value is None:
        return err("NUM")
    hist.push(store.snapshot(), "SET", cid)
    store.get(cid)[field] = value
    store.version += 1
    return "OK %s %s %d" % (cid, field, value)


def cmd_del(store, hist, args):
    if len(args) != 1:
        return err("ARGS")
    cid = args[0]
    if not store.has(cid):
        return err("NOTFOUND")
    hist.push(store.snapshot(), "DEL", cid)
    store.remove(cid)
    return "OK %s" % cid


def cmd_move(store, hist, args):
    if len(args) != 2:
        return err("ARGS")
    cid, raw = args[0], args[1]
    pos = parse_uint(raw, 0, 100000)
    if pos is None:
        return err("NUM")
    if not store.has(cid):
        return err("NOTFOUND")
    if store.size() == 0 or pos >= store.size():
        return err("DOMAIN")
    hist.push(store.snapshot(), "MOVE", cid)
    result = store.move(cid, pos)
    if result < 0:
        return err("DOMAIN")
    return "OK %s %d" % (cid, pos)


def scaled_base(store, cid):
    clip = store.get(cid)
    if clip is None:
        return 0
    return base_of(clip)
