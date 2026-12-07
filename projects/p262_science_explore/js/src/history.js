"use strict";

const { Item } = require("./store");

function record(store, kind, ident, cost = 0, quality = 0, runs = 0, last = 0, field = -1) {
  if (store.history.length >= 4096) {
    store.history.shift();
  }
  store.history.push({ kind, ident, cost, quality, runs, last, field });
}

function undo(store) {
  if (store.history.length === 0) {
    return ["ERR EMPTY"];
  }
  const action = store.history.pop();
  const item = store.get(action.ident);
  if (action.kind === "ADD") {
    if (item === undefined) {
      return ["ERR NOTFOUND"];
    }
    store.remove(action.ident);
  } else if (action.kind === "DEL") {
    if (item !== undefined) {
      return ["ERR EXISTS"];
    }
    store.add(new Item(action.ident, action.field, action.cost,
      action.quality, action.runs, action.last));
  } else if (action.kind === "SET") {
    if (item === undefined) {
      return ["ERR NOTFOUND"];
    }
    item.cost = action.cost;
    item.quality = action.quality;
  } else if (action.kind === "RUN") {
    if (item === undefined) {
      return ["ERR NOTFOUND"];
    }
    item.runs = action.runs;
    item.last = action.last;
  }
  return ["UNDO " + action.kind + " " + action.ident];
}

module.exports = { record, undo };
