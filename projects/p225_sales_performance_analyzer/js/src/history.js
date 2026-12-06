"use strict";

const { MAX_HISTORY, makeRecord } = require("./store");

class History {
  constructor() {
    this.actions = [];
    this.replays = 0;
  }

  record(action) {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push(action);
    return true;
  }

  depth() {
    return this.actions.length;
  }

  pop() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }

  clear() {
    this.actions = [];
  }
}

function applyInverse(store, action) {
  const op = action.op;
  const rid = action.id;
  if (op === "ADD") {
    if (!store.has(rid)) {
      return op;
    }
    store.remove(rid);
  } else if (op === "UPDATE") {
    if (store.has(rid)) {
      store.replace(rid, action.amount, action.units);
    }
  } else if (op === "DEL") {
    if (!store.has(rid)) {
      const old = action.rec;
      store.insert(makeRecord(rid, old.rep, old.region, old.amount, old.units));
    }
  } else {
    return "NONE";
  }
  return op;
}

module.exports = { History, applyInverse };
