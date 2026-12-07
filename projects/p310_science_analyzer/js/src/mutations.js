const { Item } = require("./store");
const { History } = require("./history");

function applyAdd(store, history, ident, metric, value) {
  const item = new Item(ident, metric, value);
  if (!store.add(item)) {
    return "ERR DUP";
  }
  history.recordAdd(item);
  return "OK ADD " + ident;
}

function applyUpdate(store, history, ident, value) {
  const oldValue = store.update(ident, value);
  if (oldValue === null) {
    return "ERR MISSING";
  }
  history.recordUpdate(ident, oldValue);
  return "OK UPDATE " + ident + " " + String(value);
}

function applyDelete(store, history, ident) {
  const item = store.remove(ident);
  if (item === null) {
    return "ERR MISSING";
  }
  history.recordDelete(item);
  return "OK DEL " + ident;
}

function applyUndo(store, history) {
  if (history.empty()) {
    return "ERR EMPTY";
  }
  const action = history.undo(store);
  return "OK UNDO " + action.kind + " " + action.ident;
}

module.exports = { applyAdd, applyUpdate, applyDelete, applyUndo };
