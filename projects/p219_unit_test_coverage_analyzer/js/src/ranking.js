"use strict";

const { parseInteger } = require("./parser");
const { bpsOf, summaryLine } = require("./analytics");

function collectEntries(store) {
  const entries = [];
  for (const fid of store.fileOrder) {
    const src = store.files.get(fid);
    const covered = store.covered(fid);
    entries.push({ fid: fid, bps: bpsOf(covered, src.total), covered: covered, total: src.total });
  }
  entries.sort((a, b) => {
    if (a.bps !== b.bps) {
      return a.bps - b.bps;
    }
    if (a.fid < b.fid) {
      return -1;
    }
    return a.fid > b.fid ? 1 : 0;
  });
  return entries;
}

function rankReport(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const k = parseInteger(args[0]);
  if (k === null) {
    return ["ERR ARGS"];
  }
  if (k < 0) {
    return ["ERR RANGE"];
  }
  const entries = collectEntries(store);
  const limit = k < entries.length ? k : entries.length;
  const lines = ["RANK " + limit];
  let pos = 1;
  for (const entry of entries.slice(0, limit)) {
    lines.push("R " + pos + " " + entry.fid + " " + entry.bps + " " + entry.covered + "/" + entry.total);
    pos += 1;
  }
  lines.push(summaryLine(store));
  return lines;
}

module.exports = { collectEntries, rankReport };
