"use strict";

const { record } = require("./history");

function addEntry(store, history, entryId, category, minutes) {
  if (store.contains(entryId)) {
    return "ERR DUP";
  }
  if (!store.put(entryId, category, minutes)) {
    return "ERR FULL";
  }
  record(history, entryId, null, 0, false);
  return "OK ADD " + entryId;
}

function updateEntry(store, history, entryId, category, minutes) {
  const current = store.find(entryId);
  if (current === undefined) {
    return "ERR NOID";
  }
  const previousCategory = current.category;
  const previousMinutes = current.minutes;
  if (!store.put(entryId, category, minutes)) {
    return "ERR FULL";
  }
  record(history, entryId, previousCategory, previousMinutes, true);
  return "OK UPDATE " + entryId;
}

function deleteEntry(store, history, entryId) {
  const current = store.find(entryId);
  if (current === undefined) {
    return "ERR NOID";
  }
  record(history, entryId, current.category, current.minutes, true);
  store.remove(entryId);
  return "OK DEL " + entryId;
}

module.exports = { addEntry, updateEntry, deleteEntry };
