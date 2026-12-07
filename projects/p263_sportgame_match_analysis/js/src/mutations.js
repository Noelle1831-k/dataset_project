"use strict";

const { AppError } = require("./parser");
const { copyMatch, makeMatch } = require("./store");

class MutationError extends AppError {}

function applyAdd(store, history, fields) {
  const record = makeMatch(fields);
  store.add(record);
  history.push("ADD", record.id, null, copyMatch(record));
  return { action: "ADD", id: record.id };
}

function applyUpdate(store, history, fields) {
  const old = store.get(fields.id);
  if (old === null) {
    throw new MutationError("NOT_FOUND");
  }
  const updated = copyMatch(old);
  updated.goals = fields.goals;
  updated.assists = fields.assists;
  updated.minutes = fields.minutes;
  updated.rating = fields.rating;
  store.replace(updated);
  history.push("UPDATE", fields.id, copyMatch(old), copyMatch(updated));
  return { action: "UPDATE", id: fields.id };
}

function applyDelete(store, history, key) {
  const old = store.get(key);
  if (old === null) {
    throw new MutationError("NOT_FOUND");
  }
  store.remove(key);
  history.push("DELETE", key, copyMatch(old), null);
  return { action: "DELETE", id: key };
}

function applyUndo(store, history) {
  const entry = history.pop();
  if (entry === null) {
    throw new MutationError("NO_HISTORY");
  }
  if (entry.action === "ADD") {
    store.remove(entry.id);
  } else if (entry.action === "UPDATE") {
    store.replace(entry.before);
  } else if (entry.action === "DELETE") {
    store.add(entry.before);
  } else {
    throw new MutationError("NO_HISTORY");
  }
  return { action: entry.action, id: entry.id };
}

module.exports = {
  MutationError,
  applyAdd,
  applyDelete,
  applyUndo,
  applyUpdate,
};
