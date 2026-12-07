"""Read-only queries: per-file coverage report and uncovered gap scan."""

from parser import valid_id
from analytics import bps_of


def coverage_report(store, args):
    """COVERAGE <fid> — covered lines, total lines and basis points."""
    if len(args) != 1 or not valid_id(args[0]):
        return ["ERR ARGS"]
    fid = args[0]
    src = store.get_file(fid)
    if src is None:
        return ["ERR NOENT"]
    covered = store.covered(fid)
    return ["COVERAGE %s %d/%d %d" % (fid, covered, src.total, bps_of(covered, src.total))]


def collect_gaps(src):
    """Complement of the merged intervals, walked with a moving cursor."""
    gaps = []
    cursor = 1
    for lo, hi in src.intervals:
        if lo > cursor:
            gaps.append((cursor, lo - 1))
        cursor = hi + 1
        if cursor > src.total:
            break
    if cursor <= src.total:
        gaps.append((cursor, src.total))
    return gaps


def gap_report(store, args):
    """GAPS <fid> — header line followed by every uncovered range."""
    if len(args) != 1 or not valid_id(args[0]):
        return ["ERR ARGS"]
    fid = args[0]
    src = store.get_file(fid)
    if src is None:
        return ["ERR NOENT"]
    gaps = collect_gaps(src)
    lines = ["GAPS %s %d" % (fid, len(gaps))]
    for lo, hi in gaps:
        lines.append("GAP %d %d" % (lo, hi))
    return lines
