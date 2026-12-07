"use strict";

const store = require("./store");

const HISTORY_LIMIT = 500;

function push(hist, record) {
  hist.push(record);
  while (hist.length > HISTORY_LIMIT) {
    hist.shift();
  }
  return hist.length;
}

function kindOf(record) {
  if (record === undefined || record === null) {
    return "";
  }
  return record.op || "";
}

function cmdUndo(st, hist, toks) {
  if (toks.length !== 1) {
    return ["ERR ARG"];
  }
  if (hist.length === 0) {
    return ["ERR EMPTY"];
  }
  const record = hist.pop();
  const op = kindOf(record);
  if (op === "SUITE") {
    store.dropSuite(st, record.sid);
    return ["OK UNDO SUITE"];
  }
  if (op === "CASE") {
    st.cases.delete(record.case.cid);
    return ["OK UNDO CASE"];
  }
  if (op === "UPDATE") {
    st.cases.set(record.case.cid, store.cloneCase(record.case));
    return ["OK UNDO UPDATE"];
  }
  if (op === "DEL") {
    st.cases.set(record.case.cid, store.cloneCase(record.case));
    return ["OK UNDO DEL"];
  }
  return ["ERR CMD"];
}

module.exports = { HISTORY_LIMIT, push, kindOf, cmdUndo };
