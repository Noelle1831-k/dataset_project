"use strict";

const pr = require("./parser");

function parseBound(token) {
  const value = pr.parseInteger(token);
  if (value === null) {
    throw new pr.CmdError("ARG");
  }
  if (value < 0 || value > pr.SIZE_MAX) {
    throw new pr.CmdError("RANGE");
  }
  return value;
}

function accept(rec, low, high) {
  return rec.size >= low && rec.size <= high;
}

function listFiles(store, args) {
  pr.arity(args, 3);
  const kind = args[0];
  if (kind !== "ALL" && !pr.validKind(kind)) {
    throw new pr.CmdError("KIND");
  }
  const low = parseBound(args[1]);
  const high = parseBound(args[2]);
  if (low > high) {
    throw new pr.CmdError("RANGE");
  }
  const hits = [];
  const pool = store.byKind(kind);
  for (let i = 0; i < pool.length; i++) {
    if (!accept(pool[i], low, high)) {
      continue;
    }
    hits.push(pool[i]);
  }
  const lines = ["OK LIST " + hits.length];
  for (let i = 0; i < hits.length; i++) {
    const rec = hits[i];
    lines.push("FILE " + rec.id + " " + rec.name + " " + rec.kind + " " +
      rec.dur + " " + rec.size + " " + rec.date);
  }
  return lines;
}

module.exports = { parseBound, accept, listFiles };
