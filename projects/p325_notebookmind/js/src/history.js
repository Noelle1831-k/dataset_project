"use strict";

const { removeIdea, restoreIdea, removeLink, setLink } = require("./store");

function historySize(store) {
  return store.history.length;
}

function undoLast(store) {
  if (store.history.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const entry = store.history.pop();
  const action = entry.action;
  if (action === "CREATE") {
    removeIdea(store, entry.idea.id);
  } else if (action === "UPDATE") {
    restoreIdea(store, entry.old);
  } else if (action === "DELETE") {
    restoreIdea(store, entry.idea);
  } else if (action === "LINK") {
    if (entry.existed) {
      setLink(store, entry.left, entry.right, entry.old);
    } else {
      removeLink(store, entry.left, entry.right);
    }
  } else {
    return "ERR CMD";
  }
  return "OK UNDO " + action;
}

module.exports = { historySize, undoLast };
