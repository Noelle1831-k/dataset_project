"use strict";

const { validId } = require("./parser");
const { bpsOf } = require("./analytics");

function coverageReport(store, args) {
  if (args.length !== 1 || !validId(args[0])) {
    return ["ERR ARGS"];
  }
  const src = store.getFile(args[0]);
  if (!src) {
    return ["ERR NOENT"];
  }
  const covered = store.covered(args[0]);
  return ["COVERAGE " + args[0] + " " + covered + "/" + src.total + " " + bpsOf(covered, src.total)];
}

function collectGaps(src) {
  const gaps = [];
  let cursor = 1;
  for (const [lo, hi] of src.intervals) {
    if (lo > cursor) {
      gaps.push([cursor, lo - 1]);
    }
    cursor = hi + 1;
    if (cursor > src.total) {
      break;
    }
  }
  if (cursor <= src.total) {
    gaps.push([cursor, src.total]);
  }
  return gaps;
}

function gapReport(store, args) {
  if (args.length !== 1 || !validId(args[0])) {
    return ["ERR ARGS"];
  }
  const src = store.getFile(args[0]);
  if (!src) {
    return ["ERR NOENT"];
  }
  const gaps = collectGaps(src);
  const lines = ["GAPS " + args[0] + " " + gaps.length];
  for (const [lo, hi] of gaps) {
    lines.push("GAP " + lo + " " + hi);
  }
  return lines;
}

module.exports = { coverageReport, collectGaps, gapReport };
