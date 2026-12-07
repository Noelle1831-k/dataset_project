"use strict";

const parser = require("./parser");
const store = require("./store");

function undoLast(tracker) {
  if (tracker.hist.length === 0) {
    throw new parser.CommandError("ERR UNDO");
  }
  const record = tracker.hist.pop();
  const kind = record.kind;
  const sid = record.sid;

  if (kind === "ADD") {
    tracker.drop(sid);
  } else if (kind === "DEL") {
    tracker.put(record.old.copy());
  } else if (kind === "UPD") {
    tracker.put(record.old.copy());
  } else if (kind === "INIT") {
    tracker.restore(record.snap);
  } else {
    throw new parser.CommandError("ERR UNDO");
  }

  return "OK UNDO " + kind + " " + sid;
}

function historyDepth(tracker) {
  return tracker.hist.length;
}

function canUndo(tracker) {
  return tracker.hist.length > 0;
}

function describeRecord(record) {
  return record.kind + ":" + record.sid;
}

module.exports = { undoLast, historyDepth, canUndo, describeRecord };
