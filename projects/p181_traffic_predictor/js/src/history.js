"use strict";

const parser = require("./parser");
const store = require("./store");

function createHistory() {
  return { stack: [], pushes: 0 };
}

function depth(hist) {
  return hist.stack.length;
}

function record(hist, kind, sid, snap, hour, prev) {
  if (hist.stack.length >= parser.MAX_HISTORY) {
    hist.stack.shift();
  }
  hist.stack.push({ kind, sid, snap, hour, prev });
  hist.pushes += 1;
}

function recordAdd(hist, sid) {
  record(hist, "ADD", sid, null, -1, null);
}

function recordDel(hist, seg) {
  record(hist, "DEL", seg.sid, store.snapshot(seg), -1, null);
}

function recordObs(hist, sid, hour, prev) {
  record(hist, "OBS", sid, null, hour, prev);
}

function undo(hist, st) {
  if (hist.stack.length === 0) {
    return null;
  }
  const action = hist.stack.pop();
  if (action.kind === "ADD") {
    store.remove(st, action.sid);
    return action.kind;
  }
  if (action.kind === "DEL") {
    const seg = store.buildSegment(action.sid, action.snap);
    store.add(st, seg);
    return action.kind;
  }
  const seg = store.get(st, action.sid);
  if (seg === null) {
    return null;
  }
  if (action.prev === null) {
    store.clearObs(seg, action.hour);
  } else {
    store.putObs(seg, action.hour, action.prev[0], action.prev[1], action.prev[2]);
  }
  return action.kind;
}

module.exports = { createHistory, depth, record, recordAdd, recordDel, recordObs, undo };
