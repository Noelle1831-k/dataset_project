"use strict";

const { CAPACITY } = require("./store");
const { HISTORY_LIMIT, makeSet, makeDel } = require("./history");

function addRecord(dataset, history, ident, value) {
  if (dataset.has(ident)) {
    return "DUP_ID";
  }
  if (!dataset.canInsert(1)) {
    return "CAP";
  }
  dataset.rawPut(ident, value);
  dataset.touch();
  history.push([makeDel(ident)]);
  return null;
}

function setRecord(dataset, history, ident, value) {
  if (!dataset.has(ident)) {
    return "NO_ID";
  }
  const previous = dataset.get(ident);
  if (previous === value) {
    return null;
  }
  dataset.rawPut(ident, value);
  dataset.touch();
  history.push([makeSet(ident, previous)]);
  return null;
}

function delRecord(dataset, history, ident) {
  if (!dataset.has(ident)) {
    return "NO_ID";
  }
  const previous = dataset.get(ident);
  dataset.rawRemove(ident);
  dataset.touch();
  history.push([makeSet(ident, previous)]);
  return null;
}

function batchApply(dataset, history, entries) {
  let fresh = 0;
  const seen = new Set();
  for (let i = 0; i < entries.length; i += 1) {
    const ident = entries[i][0];
    if (seen.has(ident)) {
      continue;
    }
    seen.add(ident);
    if (!dataset.has(ident)) {
      fresh += 1;
    }
  }
  if (!dataset.canInsert(fresh)) {
    return "CAP";
  }
  const inverse = [];
  for (let i = 0; i < entries.length; i += 1) {
    const ident = entries[i][0];
    const value = entries[i][1];
    if (dataset.has(ident)) {
      inverse.push(makeSet(ident, dataset.get(ident)));
    } else {
      inverse.push(makeDel(ident));
    }
    dataset.rawPut(ident, value);
  }
  dataset.touch();
  history.push(inverse);
  return null;
}

function batchLimitOk(size) {
  return size >= 1 && size <= 100;
}

function historyLimitOk() {
  return HISTORY_LIMIT > 0 && CAPACITY > 0;
}

module.exports = {
  addRecord,
  setRecord,
  delRecord,
  batchApply,
  batchLimitOk,
  historyLimitOk,
};
