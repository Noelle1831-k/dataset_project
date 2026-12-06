"use strict";

const { record } = require("./history");

function addSession(store, history, ident, notes) {
  if (store.has(ident)) {
    return "ID_EXISTS";
  }
  if (!store.insert(ident, notes)) {
    return "ID_EXISTS";
  }
  record(history, "ADD", ident, null);
  return null;
}

function updateSession(store, history, ident, notes) {
  const oldSession = store.get(ident);
  if (oldSession === undefined) {
    return "NO_ID";
  }
  const previous = oldSession.notes.slice();
  if (!store.update(ident, notes)) {
    return "NO_ID";
  }
  record(history, "UPDATE", ident, previous);
  return null;
}

function deleteSession(store, history, ident) {
  const previous = store.remove(ident);
  if (previous === null) {
    return "NO_ID";
  }
  record(history, "DELETE", ident, previous);
  return null;
}

module.exports = { addSession, updateSession, deleteSession };
