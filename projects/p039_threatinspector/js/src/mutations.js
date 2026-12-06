"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const storeModule = require("./store");

function cmdAdd(tokens, st, hist) {
  if (!parser.validateArity(tokens, 7)) {
    return parser.errorLine("ARG_COUNT");
  }
  const fid = parser.parseId(tokens[1]);
  if (fid === null) {
    return parser.errorLine("BAD_ID");
  }
  if (st.has(fid)) {
    return parser.errorLine("DUP_ID");
  }
  if (st.atCapacity()) {
    return parser.errorLine("CAPACITY");
  }
  const name = parser.parseName(tokens[2]);
  if (name === null) {
    return parser.errorLine("BAD_NAME");
  }
  const score = parser.parseIntStrict(tokens[3], 0, 100);
  if (score === null) {
    return parser.errorLine("BAD_INT");
  }
  const size = parser.parseIntStrict(tokens[4], 0, 1000000);
  if (size === null) {
    return parser.errorLine("BAD_INT");
  }
  const cls = parser.parseClass(tokens[5]);
  if (cls === null) {
    return parser.errorLine("BAD_CLASS");
  }
  const flags = parser.parseFlags(tokens[6]);
  if (flags === null) {
    return parser.errorLine("BAD_INT");
  }
  const rec = storeModule.newRecord(fid, name, score, size, cls, flags);
  st.insert(rec);
  hist.push({ kind: "ADD", id: fid, snapshot: storeModule.snapshotOf(rec) });
  return ["OK ADD " + fid + " " + String(ranking.threatOf(rec))];
}

function cmdUpdate(tokens, st, hist) {
  if (!parser.validateArity(tokens, 5)) {
    return parser.errorLine("ARG_COUNT");
  }
  const fid = parser.parseId(tokens[1]);
  if (fid === null) {
    return parser.errorLine("BAD_ID");
  }
  const rec = st.get(fid);
  if (rec === null) {
    return parser.errorLine("NOT_FOUND");
  }
  const score = parser.parseIntStrict(tokens[2], 0, 100);
  if (score === null) {
    return parser.errorLine("BAD_INT");
  }
  const cls = parser.parseClass(tokens[3]);
  if (cls === null) {
    return parser.errorLine("BAD_CLASS");
  }
  const flags = parser.parseFlags(tokens[4]);
  if (flags === null) {
    return parser.errorLine("BAD_INT");
  }
  hist.push({ kind: "UPDATE", id: fid, snapshot: storeModule.snapshotOf(rec) });
  rec.score = score;
  rec.cls = cls;
  rec.flags = flags;
  return ["OK UPDATE " + fid + " " + String(ranking.threatOf(rec))];
}

function cmdRemove(tokens, st, hist) {
  if (!parser.validateArity(tokens, 2)) {
    return parser.errorLine("ARG_COUNT");
  }
  const fid = parser.parseId(tokens[1]);
  if (fid === null) {
    return parser.errorLine("BAD_ID");
  }
  const rec = st.get(fid);
  if (rec === null) {
    return parser.errorLine("NOT_FOUND");
  }
  hist.push({ kind: "REMOVE", id: fid, snapshot: storeModule.snapshotOf(rec) });
  st.erase(fid);
  return ["OK REMOVE " + fid];
}

function cmdQuarantine(tokens, st, hist) {
  if (!parser.validateArity(tokens, 2)) {
    return parser.errorLine("ARG_COUNT");
  }
  const fid = parser.parseId(tokens[1]);
  if (fid === null) {
    return parser.errorLine("BAD_ID");
  }
  const rec = st.get(fid);
  if (rec === null) {
    return parser.errorLine("NOT_FOUND");
  }
  if (rec.quarantined) {
    return parser.errorLine("ALREADY_QUAR");
  }
  const threat = ranking.threatOf(rec);
  if (threat < 65) {
    return parser.errorLine("LOW_THREAT");
  }
  hist.push({ kind: "QUARANTINE", id: fid, snapshot: storeModule.snapshotOf(rec) });
  rec.quarantined = true;
  return ["OK QUARANTINE " + fid + " " + String(threat)];
}

module.exports = { cmdAdd, cmdUpdate, cmdRemove, cmdQuarantine };
