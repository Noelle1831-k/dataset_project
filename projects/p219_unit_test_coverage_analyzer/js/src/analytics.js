"use strict";

function bpsOf(covered, total) {
  if (total <= 0) {
    return 0;
  }
  return Math.floor((covered * 10000) / total);
}

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function summaryLine(store) {
  const files = store.fileOrder.length;
  let covered = 0;
  const perFile = [];
  for (const fid of store.fileOrder) {
    const src = store.files.get(fid);
    const own = store.covered(fid);
    covered += own;
    perFile.push(bpsOf(own, src.total));
  }
  const total = store.grandTotal;
  const overall = bpsOf(covered, total);
  const mean = files > 0 ? Math.floor(perFile.reduce((acc, v) => acc + v, 0) / files) : 0;
  const median = medianInt(perFile);
  let full = 0;
  let empty = 0;
  for (const bps of perFile) {
    if (bps === 10000) {
      full += 1;
    } else if (bps === 0) {
      empty += 1;
    }
  }
  return (
    "STATS files=" + files +
    " covered=" + covered + "/" + total +
    " bps=" + overall +
    " mean=" + mean +
    " median=" + median +
    " full=" + full +
    " empty=" + empty
  );
}

module.exports = { bpsOf, medianInt, summaryLine };
