"""Queue state transitions: add, priority update, conversion run, delete."""

from parser import (
    Err,
    MAX_BYTES,
    MAX_PAGES,
    cost_of,
    expect_args,
    parse_int,
    quality_of,
    resolve_conversion,
    validate_id,
)
from store import make_job


def build_record(cmd, jid, snap):
    return {"cmd": cmd, "id": jid, "snap": snap}


def cmd_add(store, hist, args):
    expect_args(args, 5)
    jid = validate_id(args[0])
    src, dst = resolve_conversion(args[1], args[2])
    nbytes = parse_int(args[3], 1, MAX_BYTES)
    pages = parse_int(args[4], 1, MAX_PAGES)
    if store.has(jid):
        raise Err("DUP")
    job = make_job(jid, src, dst, nbytes, pages)
    store.put(job)
    hist.push(build_record("ADD", jid, None))
    return "OK ADD %s PENDING" % jid


def cmd_set(store, hist, args):
    expect_args(args, 2)
    jid = validate_id(args[0])
    priority = parse_int(args[1], 0, 100)
    job = store.require(jid)
    snap = store.snapshot(jid)
    job["priority"] = priority
    hist.push(build_record("SET", jid, snap))
    return "OK SET %s %d" % (jid, priority)


def cmd_run(store, hist, args):
    expect_args(args, 1)
    jid = validate_id(args[0])
    job = store.require(jid)
    if job["status"] == "DONE":
        raise Err("STATE")
    snap = store.snapshot(jid)
    cost = cost_of(job["src"], job["dst"], job["bytes"], job["pages"])
    quality = quality_of(job["dst"], job["bytes"])
    job["status"] = "DONE"
    job["cost"] = cost
    job["quality"] = quality
    hist.push(build_record("RUN", jid, snap))
    return "OK RUN %s %d %d" % (jid, cost, quality)


def cmd_del(store, hist, args):
    expect_args(args, 1)
    jid = validate_id(args[0])
    job = store.require(jid)
    snap = store.snapshot(jid)
    store.drop(jid)
    hist.push(build_record("DEL", jid, snap))
    return "OK DEL %s" % jid
