"use strict";

const { MAX_LINES, parseInteger, parseTestArgs, validId, inLineBounds } = require("./parser");

function cmdFile(store, journal, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const fid = args[0];
  if (!validId(fid)) {
    return "ERR ARGS";
  }
  const total = parseInteger(args[1]);
  if (total === null) {
    return "ERR ARGS";
  }
  if (total < 1 || total > MAX_LINES) {
    return "ERR RANGE";
  }
  if (store.getFile(fid)) {
    return "ERR DUP";
  }
  store.addFile(fid, total);
  journal.push("FILE", fid, null, 0, 0);
  return "OK FILE " + fid + " " + total;
}

function cmdTest(store, journal, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const parsed = parseTestArgs(args);
  if (!parsed) {
    return "ERR ARGS";
  }
  const src = store.getFile(parsed.fid);
  if (!src) {
    return "ERR NOENT";
  }
  if (!inLineBounds(parsed.lo, src.total) || !inLineBounds(parsed.hi, src.total)) {
    return "ERR RANGE";
  }
  if (parsed.lo > parsed.hi) {
    return "ERR RANGE";
  }
  if (store.getTest(parsed.tid)) {
    return "ERR DUP";
  }
  const covered = store.addTest(parsed.tid, parsed.fid, parsed.lo, parsed.hi);
  journal.push("TEST", parsed.tid, parsed.fid, parsed.lo, parsed.hi);
  return "OK TEST " + parsed.tid + " " + parsed.fid + " " + covered + " " + src.total;
}

function cmdDrop(store, journal, args) {
  if (args.length !== 1 || !validId(args[0])) {
    return "ERR ARGS";
  }
  const tid = args[0];
  const test = store.getTest(tid);
  if (!test) {
    return "ERR NOENT";
  }
  const fid = test.fid;
  const lo = test.lo;
  const hi = test.hi;
  store.removeTest(tid);
  journal.push("DROP", tid, fid, lo, hi);
  const src = store.getFile(fid);
  return "OK DROP " + tid + " " + store.covered(fid) + " " + src.total;
}

module.exports = { cmdFile, cmdTest, cmdDrop };
