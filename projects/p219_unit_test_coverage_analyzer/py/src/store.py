"""Entity containers, index lookups and interval-union primitives."""


def interval_len(intervals):
    """Total number of lines covered by a disjoint, sorted interval list."""
    total = 0
    for lo, hi in intervals:
        total += hi - lo + 1
    return total


def merge_interval(intervals, lo, hi):
    """Insert an inclusive range into a sorted disjoint list and merge."""
    result = []
    placed = False
    for cur_lo, cur_hi in intervals:
        if cur_hi + 1 < lo:
            result.append((cur_lo, cur_hi))
            continue
        if hi + 1 < cur_lo:
            if not placed:
                result.append((lo, hi))
                placed = True
            result.append((cur_lo, cur_hi))
            continue
        if cur_lo < lo:
            lo = cur_lo
        if cur_hi > hi:
            hi = cur_hi
    if not placed:
        result.append((lo, hi))
    intervals[:] = result
    return interval_len(result)


class SourceFile:
    """A source file and the merged coverage intervals of its tests."""

    __slots__ = ("fid", "total", "intervals")

    def __init__(self, fid, total):
        self.fid = fid
        self.total = total
        self.intervals = []


class TestCase:
    """A unit test mapped onto one inclusive line range of a file."""

    __slots__ = ("tid", "fid", "lo", "hi")

    def __init__(self, tid, fid, lo, hi):
        self.tid = tid
        self.fid = fid
        self.lo = lo
        self.hi = hi


class Store:
    """Registry of files and tests plus aggregate counters."""

    def __init__(self):
        self.files = {}
        self.file_order = []
        self.tests = {}
        self.grand_total = 0

    def get_file(self, fid):
        return self.files.get(fid)

    def add_file(self, fid, total):
        self.files[fid] = SourceFile(fid, total)
        self.file_order.append(fid)
        self.grand_total += total

    def remove_file(self, fid):
        src = self.files.get(fid)
        if src is None:
            return False
        self.grand_total -= src.total
        del self.files[fid]
        self.file_order.remove(fid)
        return True

    def get_test(self, tid):
        return self.tests.get(tid)

    def has_tests(self, fid):
        for test in self.tests.values():
            if test.fid == fid:
                return True
        return False

    def add_test(self, tid, fid, lo, hi):
        self.tests[tid] = TestCase(tid, fid, lo, hi)
        src = self.files[fid]
        return merge_interval(src.intervals, lo, hi)

    def restore_test(self, tid, fid, lo, hi):
        self.tests[tid] = TestCase(tid, fid, lo, hi)
        return merge_interval(self.files[fid].intervals, lo, hi)

    def remove_test(self, tid):
        test = self.tests.pop(tid, None)
        if test is None:
            return None
        self.rebuild(test.fid)
        return test

    def rebuild(self, fid):
        """Recompute the union of all live tests that target this file."""
        src = self.files[fid]
        live = [t for t in self.tests.values() if t.fid == fid]
        live.sort(key=lambda t: (t.lo, t.hi))
        src.intervals = []
        for test in live:
            merge_interval(src.intervals, test.lo, test.hi)
        return interval_len(src.intervals)

    def covered(self, fid):
        return interval_len(self.files[fid].intervals)
