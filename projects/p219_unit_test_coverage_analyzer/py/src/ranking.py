"""Deterministic multi-key ranking of files by coverage."""

from parser import parse_int
import analytics


def rank_key(entry):
    """Primary key is coverage; ties break on the file id, ascending."""
    return (entry[1], entry[0])


def collect_entries(store):
    entries = []
    for fid in store.file_order:
        src = store.files[fid]
        covered = store.covered(fid)
        entries.append((fid, analytics.bps_of(covered, src.total), covered, src.total))
    entries.sort(key=rank_key)
    return entries


def rank_report(store, args):
    """RANK <k> — worst-covered files first, then a global statistics line."""
    if len(args) != 1:
        return ["ERR ARGS"]
    k = parse_int(args[0])
    if k is None:
        return ["ERR ARGS"]
    if k < 0:
        return ["ERR RANGE"]
    entries = collect_entries(store)
    limit = k if k < len(entries) else len(entries)
    lines = ["RANK %d" % limit]
    pos = 1
    for fid, bps, covered, total in entries[:limit]:
        lines.append("R %d %s %d %d/%d" % (pos, fid, bps, covered, total))
        pos += 1
    lines.append(analytics.summary_line(store))
    return lines
