"use strict";

function intervalLen(intervals) {
  let total = 0;
  for (const [lo, hi] of intervals) {
    total += hi - lo + 1;
  }
  return total;
}

function mergeInterval(intervals, lo, hi) {
  const result = [];
  let placed = false;
  for (const [curLo, curHi] of intervals) {
    if (curHi + 1 < lo) {
      result.push([curLo, curHi]);
      continue;
    }
    if (hi + 1 < curLo) {
      if (!placed) {
        result.push([lo, hi]);
        placed = true;
      }
      result.push([curLo, curHi]);
      continue;
    }
    if (curLo < lo) {
      lo = curLo;
    }
    if (curHi > hi) {
      hi = curHi;
    }
  }
  if (!placed) {
    result.push([lo, hi]);
  }
  intervals.length = 0;
  for (const pair of result) {
    intervals.push(pair);
  }
  return intervalLen(result);
}

class SourceFile {
  constructor(fid, total) {
    this.fid = fid;
    this.total = total;
    this.intervals = [];
  }
}

class TestCase {
  constructor(tid, fid, lo, hi) {
    this.tid = tid;
    this.fid = fid;
    this.lo = lo;
    this.hi = hi;
  }
}

class Store {
  constructor() {
    this.files = new Map();
    this.fileOrder = [];
    this.tests = new Map();
    this.grandTotal = 0;
  }

  getFile(fid) {
    return this.files.get(fid);
  }

  addFile(fid, total) {
    this.files.set(fid, new SourceFile(fid, total));
    this.fileOrder.push(fid);
    this.grandTotal += total;
  }

  removeFile(fid) {
    const src = this.files.get(fid);
    if (!src) {
      return false;
    }
    this.grandTotal -= src.total;
    this.files.delete(fid);
    const at = this.fileOrder.indexOf(fid);
    if (at >= 0) {
      this.fileOrder.splice(at, 1);
    }
    return true;
  }

  getTest(tid) {
    return this.tests.get(tid);
  }

  hasTests(fid) {
    for (const test of this.tests.values()) {
      if (test.fid === fid) {
        return true;
      }
    }
    return false;
  }

  addTest(tid, fid, lo, hi) {
    this.tests.set(tid, new TestCase(tid, fid, lo, hi));
    return mergeInterval(this.files.get(fid).intervals, lo, hi);
  }

  restoreTest(tid, fid, lo, hi) {
    this.tests.set(tid, new TestCase(tid, fid, lo, hi));
    return mergeInterval(this.files.get(fid).intervals, lo, hi);
  }

  removeTest(tid) {
    const test = this.tests.get(tid);
    if (!test) {
      return null;
    }
    this.tests.delete(tid);
    this.rebuild(test.fid);
    return test;
  }

  rebuild(fid) {
    const src = this.files.get(fid);
    const live = [];
    for (const test of this.tests.values()) {
      if (test.fid === fid) {
        live.push(test);
      }
    }
    live.sort((a, b) => (a.lo - b.lo) || (a.hi - b.hi));
    src.intervals = [];
    for (const test of live) {
      mergeInterval(src.intervals, test.lo, test.hi);
    }
    return intervalLen(src.intervals);
  }

  covered(fid) {
    return intervalLen(this.files.get(fid).intervals);
  }
}

module.exports = {
  intervalLen,
  mergeInterval,
  SourceFile,
  TestCase,
  Store,
};
