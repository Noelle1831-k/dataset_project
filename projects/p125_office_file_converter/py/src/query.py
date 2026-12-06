"""Filtered listing and range scans over the job store."""

from parser import FORMATS, Err, expect_args


def select_jobs(store, scope):
    picked = []
    for jid in store.ids():
        job = store.get(jid)
        if scope == "ALL" or job["dst"] == scope:
            picked.append(job)
    return picked


def format_row(job):
    return "JOB %s %s %s %s %d %d" % (
        job["id"],
        job["src"],
        job["dst"],
        job["status"],
        job["priority"],
        job["bytes"],
    )


def cmd_list(store, args):
    expect_args(args, 1)
    scope = args[0].upper()
    if scope != "ALL" and scope not in FORMATS:
        raise Err("FORMAT")
    jobs = select_jobs(store, scope)
    lines = ["LIST %d" % len(jobs)]
    for job in jobs:
        lines.append(format_row(job))
    return lines


def count_where(store, field, value):
    total = 0
    for jid in store.ids():
        if store.get(jid)[field] == value:
            total += 1
    return total
