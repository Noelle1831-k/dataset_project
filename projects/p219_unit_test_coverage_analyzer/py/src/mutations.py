"""State transitions: file creation, test insertion and test deletion."""

from parser import MAX_LINES, parse_int, parse_test_args, valid_id, in_line_bounds


def cmd_file(store, journal, args):
    """FILE <fid> <lines> — register a source file."""
    if len(args) != 2:
        return "ERR ARGS"
    fid = args[0]
    if not valid_id(fid):
        return "ERR ARGS"
    total = parse_int(args[1])
    if total is None:
        return "ERR ARGS"
    if total < 1 or total > MAX_LINES:
        return "ERR RANGE"
    if store.get_file(fid) is not None:
        return "ERR DUP"
    store.add_file(fid, total)
    journal.push("FILE", fid, None, 0, 0)
    return "OK FILE %s %d" % (fid, total)


def cmd_test(store, journal, args):
    """TEST <tid> <fid> <a> <b> — attach a unit test range to a file."""
    if len(args) != 4:
        return "ERR ARGS"
    parsed = parse_test_args(args)
    if parsed is None:
        return "ERR ARGS"
    tid, fid, lo, hi = parsed
    src = store.get_file(fid)
    if src is None:
        return "ERR NOENT"
    if not in_line_bounds(lo, src.total) or not in_line_bounds(hi, src.total) or lo > hi:
        return "ERR RANGE"
    if store.get_test(tid) is not None:
        return "ERR DUP"
    covered = store.add_test(tid, fid, lo, hi)
    journal.push("TEST", tid, fid, lo, hi)
    return "OK TEST %s %s %d %d" % (tid, fid, covered, src.total)


def cmd_drop(store, journal, args):
    """DROP <tid> — remove a unit test and rebuild the coverage union."""
    if len(args) != 1 or not valid_id(args[0]):
        return "ERR ARGS"
    tid = args[0]
    test = store.get_test(tid)
    if test is None:
        return "ERR NOENT"
    fid = test.fid
    lo = test.lo
    hi = test.hi
    store.remove_test(tid)
    journal.push("DROP", tid, fid, lo, hi)
    src = store.get_file(fid)
    return "OK DROP %s %d %d" % (tid, store.covered(fid), src.total)
