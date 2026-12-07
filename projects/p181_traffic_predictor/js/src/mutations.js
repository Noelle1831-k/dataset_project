"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function cmdAdd(st, hist, tokens) {
  const sid = parser.parseBounded(tokens[1], 1, parser.MAX_ID);
  if (sid.err !== null) {
    return sid.err;
  }
  if (!parser.validName(tokens[2])) {
    return "ERR TYPE";
  }
  const cls = parser.parseClass(tokens[3]);
  if (cls === null) {
    return "ERR TYPE";
  }
  const lanes = parser.parseBounded(tokens[4], 1, parser.MAX_LANES);
  if (lanes.err !== null) {
    return lanes.err;
  }
  const lengthM = parser.parseBounded(tokens[5], 10, 100000);
  if (lengthM.err !== null) {
    return lengthM.err;
  }
  if (store.contains(st, sid.value)) {
    return "ERR DUP";
  }
  if (!store.hasRoom(st)) {
    return "ERR FULL";
  }
  const seg = store.createSegment(sid.value, tokens[2], cls, lanes.value, lengthM.value);
  store.add(st, seg);
  history.recordAdd(hist, sid.value);
  return "OK ADD " + sid.value;
}

function cmdObs(st, hist, tokens) {
  const sid = parser.parseBounded(tokens[1], 1, parser.MAX_ID);
  if (sid.err !== null) {
    return sid.err;
  }
  if (!store.contains(st, sid.value)) {
    return "ERR NOTFOUND";
  }
  const hour = parser.parseBounded(tokens[2], 0, 23);
  if (hour.err !== null) {
    return hour.err;
  }
  const vehicles = parser.parseBounded(tokens[3], 0, 100000);
  if (vehicles.err !== null) {
    return vehicles.err;
  }
  const speed = parser.parseBounded(tokens[4], 0, 200);
  if (speed.err !== null) {
    return speed.err;
  }
  const occ = parser.parseBounded(tokens[5], 0, 10000);
  if (occ.err !== null) {
    return occ.err;
  }
  const seg = store.get(st, sid.value);
  const prev = store.putObs(seg, hour.value, vehicles.value, speed.value, occ.value);
  history.recordObs(hist, sid.value, hour.value, prev);
  return "OK OBS " + sid.value + " " + hour.value + " " + vehicles.value;
}

function cmdDel(st, hist, tokens) {
  const sid = parser.parseBounded(tokens[1], 1, parser.MAX_ID);
  if (sid.err !== null) {
    return sid.err;
  }
  if (!store.contains(st, sid.value)) {
    return "ERR NOTFOUND";
  }
  const seg = store.get(st, sid.value);
  history.recordDel(hist, seg);
  store.remove(st, sid.value);
  return "OK DEL " + sid.value;
}

function cmdUndo(st, hist) {
  const kind = history.undo(hist, st);
  if (kind === null) {
    return "ERR EMPTY";
  }
  return "OK UNDO " + kind;
}

module.exports = { cmdAdd, cmdObs, cmdDel, cmdUndo };
