"use strict";

const { MAX_HISTORY } = require("./store");

function pushHistory(store, record) {
  if (store.hist.length >= MAX_HISTORY) {
    return false;
  }
  store.hist.push(record);
  return true;
}

function replayInverse(store, record) {
  const tag = record[0];
  if (tag === "del") {
    store.remove(record[1]);
  } else if (tag === "upd") {
    const entry = store.find(record[1]);
    entry.cents = record[2];
    entry.day = record[3];
  } else if (tag === "add") {
    store.add(record[1]);
  } else {
    const cat = record[1];
    if (record[2] === null) {
      store.removeGoal(cat);
    } else {
      store.setGoal(cat, record[2]);
    }
  }
}

function handleUndo(store) {
  if (store.hist.length === 0) {
    return ["ERR NOTHING"];
  }
  const record = store.hist.pop();
  replayInverse(store, record);
  return ["OK UNDO " + String(store.hist.length)];
}

module.exports = { pushHistory, replayInverse, handleUndo };
