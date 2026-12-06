"use strict";

const store = require("./store");

const MAX_HISTORY = 4096;
const entries = [];

function reset() {
  entries.length = 0;
}

function record(entry) {
  if (entries.length >= MAX_HISTORY) {
    entries.shift();
  }
  entries.push(entry);
}

function pushListAdd(listId) {
  record({ kind: "LIST_ADD", list_id: listId });
}

function pushItemAdd(itemId) {
  record({ kind: "ITEM_ADD", item_id: itemId });
}

function pushItemUpdate(item) {
  record({
    kind: "ITEM_UPDATE",
    item_id: item.id,
    qty: item.qty,
    price: item.price,
    priority: item.priority,
  });
}

function pushItemRemove(item) {
  record({ kind: "ITEM_REMOVE", item_id: item.id, record: Object.assign({}, item) });
}

function pushCheck(itemId) {
  record({ kind: "CHECK", item_id: itemId });
}

function depth() {
  return entries.length;
}

function undo() {
  if (entries.length === 0) {
    console.log("ERR EMPTY_HISTORY");
    return;
  }
  const entry = entries.pop();
  const kind = entry.kind;
  if (kind === "LIST_ADD") {
    store.removeList(entry.list_id);
  } else if (kind === "ITEM_ADD") {
    store.removeItem(entry.item_id);
  } else if (kind === "ITEM_UPDATE") {
    const target = store.findItem(entry.item_id);
    if (target !== null) {
      target.qty = entry.qty;
      target.price = entry.price;
      target.priority = entry.priority;
    }
  } else if (kind === "ITEM_REMOVE") {
    store.addItem(entry.record);
  } else if (kind === "CHECK") {
    const target = store.findItem(entry.item_id);
    if (target !== null) {
      target.done = 0;
    }
  }
  console.log("OK UNDO " + kind);
}

module.exports = {
  MAX_HISTORY,
  entries,
  reset,
  record,
  pushListAdd,
  pushItemAdd,
  pushItemUpdate,
  pushItemRemove,
  pushCheck,
  depth,
  undo,
};
