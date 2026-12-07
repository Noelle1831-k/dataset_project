"use strict";

const { makeItem } = require("./store");
const { scoreOf } = require("./ranking");

function addClip(store, history, itemId, durationMs, quality, cuts) {
  if (store.contains(itemId)) {
    return "ERR DUPLICATE";
  }
  const item = makeItem(itemId, durationMs, quality, cuts);
  if (!store.insert(item)) {
    return "ERR CAPACITY";
  }
  history.push("ADD", itemId, null);
  return `OK ADD ${itemId} ${scoreOf(item)}`;
}

function editClip(store, history, itemId, cutMs, transitionMs, boost) {
  const item = store.find(itemId);
  if (item === undefined || item === null) {
    return "ERR NOT_FOUND";
  }
  const previous = { ...item };
  item.cut_ms = cutMs;
  item.transition_ms = transitionMs;
  item.boost = boost;
  item.edits += 1;
  history.push("EDIT", itemId, previous);
  return `OK EDIT ${itemId} ${scoreOf(item)}`;
}

function deleteClip(store, history, itemId) {
  const item = store.find(itemId);
  if (item === undefined || item === null) {
    return "ERR NOT_FOUND";
  }
  const previous = { ...item };
  store.remove(itemId);
  history.push("DEL", itemId, previous);
  return `OK DEL ${itemId}`;
}

function undoClip(store, history) {
  const snapshot = history.pop();
  if (snapshot === null) {
    return "ERR UNDO_EMPTY";
  }
  const op = snapshot.op;
  const itemId = snapshot.id;
  if (op === "ADD") {
    store.remove(itemId);
  } else if (snapshot.previous !== null) {
    store.replace({ ...snapshot.previous });
  }
  return `OK UNDO ${op} ${itemId}`;
}

module.exports = { addClip, editClip, deleteClip, undoClip };
