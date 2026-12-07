"use strict";

const parser = require("./parser");

const MAX_UNDO = 10000;

let records = [];

function reset() {
  records = [];
}

function depth() {
  return records.length;
}

function recordAdd(store, qid) {
  records.push({ op: "ADD", qid });
}

function recordUpdate(store, qid, snapshot) {
  records.push({ op: "UPDATE", qid, snapshot });
}

function recordDelete(store, qid) {
  records.push({ op: "DELETE", qid });
}

function applyInverse(store, record) {
  if (record.op === "ADD") {
    return store.drop(record.qid);
  }
  if (record.op === "UPDATE") {
    const quest = store.find(record.qid);
    if (quest === null) {
      return false;
    }
    quest.restore(record.snapshot);
    return true;
  }
  if (record.op === "DELETE") {
    return store.markDeleted(record.qid, false);
  }
  return false;
}

function undo(store, count) {
  let applied = 0;
  let remaining = count;
  while (remaining > 0) {
    if (records.length === 0) {
      break;
    }
    const record = records.pop();
    if (applyInverse(store, record)) {
      applied += 1;
    }
    remaining -= 1;
  }
  return applied;
}

function cmdUndo(store, args) {
  if (args.length > 1) {
    console.log("ERR BAD_ARGS");
    return;
  }
  let count = 1;
  if (args.length === 1) {
    const parsed = parser.parseUint(args[0]);
    if (parsed === null) {
      console.log("ERR BAD_ARGS");
      return;
    }
    if (parsed > MAX_UNDO) {
      console.log("ERR RANGE");
      return;
    }
    count = parsed;
  }
  const applied = undo(store, count);
  console.log(`UNDO ${applied}`);
}

module.exports = {
  reset,
  depth,
  recordAdd,
  recordUpdate,
  recordDelete,
  applyInverse,
  undo,
  cmdUndo,
};
