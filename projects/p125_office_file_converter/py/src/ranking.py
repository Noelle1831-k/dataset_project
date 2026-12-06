"""Deterministic multi-key ranking of pending conversion jobs."""

from parser import expect_args, parse_int


def rank_key(job):
    return (-job["priority"], job["bytes"], job["id"])


def top_pending(store, limit):
    pool = store.pending()
    pool.sort(key=rank_key)
    if len(pool) > limit:
        del pool[limit:]
    return pool


def rank_entries(store, limit):
    entries = []
    slot = 1
    for job in top_pending(store, limit):
        entries.append((slot, job))
        slot += 1
    return entries


def render_entry(slot, job):
    return "R %d %s %d %d" % (slot, job["id"], job["priority"], job["bytes"])


def cmd_rank(store, args):
    expect_args(args, 1)
    limit = parse_int(args[0], 1, 50)
    entries = rank_entries(store, limit)
    lines = ["RANK %d" % len(entries)]
    for slot, job in entries:
        lines.append(render_entry(slot, job))
    return lines
