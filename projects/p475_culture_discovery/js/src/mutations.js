"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");

function addEntry(store, history, id, title, region, kind,
                  quality, popularity, visits) {
  if (storeModule.storeExists(store, id)) {
    return "DUPLICATE";
  }
  if (storeModule.storeFull(store)) {
    return "FULL";
  }
  const entry = storeModule.makeEntry(
    id, title, region, kind, quality, popularity, visits
  );
  storeModule.storeInsert(store, entry);
  historyModule.recordAction(history, "ADD", id, null);
  return null;
}

function normalizeField(field, value) {
  if (field === "title") {
    return parser.validTitle(value)
      ? { ok: true, value } : { ok: false, code: "BAD_TITLE" };
  }
  if (field === "region") {
    return parser.validRegion(value)
      ? { ok: true, value } : { ok: false, code: "BAD_REGION" };
  }
  if (field === "kind") {
    return parser.isKind(value)
      ? { ok: true, value } : { ok: false, code: "BAD_KIND" };
  }
  if (field === "quality" || field === "popularity") {
    const parsed = parser.parseQuality(value);
    return parsed.ok
      ? { ok: true, value: parsed.value }
      : { ok: false, code: parsed.code };
  }
  if (field === "visits") {
    const parsed = parser.parseVisits(value);
    return parsed.ok
      ? { ok: true, value: parsed.value }
      : { ok: false, code: parsed.code };
  }
  return { ok: false, code: "BAD_FIELD" };
}

function updateEntry(store, history, id, field, value) {
  const entry = storeModule.storeGet(store, id);
  if (entry === null) {
    return "NOT_FOUND";
  }
  if (parser.FIELDS.indexOf(field) < 0) {
    return "BAD_FIELD";
  }
  const normalized = normalizeField(field, value);
  if (!normalized.ok) {
    return normalized.code;
  }
  const before = storeModule.copyEntry(entry);
  entry[field] = normalized.value;
  store.order += 1;
  historyModule.recordAction(history, "UPDATE", id, before);
  return null;
}

function deleteEntry(store, history, id) {
  const removed = storeModule.storeRemove(store, id);
  if (removed === null) {
    return "NOT_FOUND";
  }
  historyModule.recordAction(history, "DELETE", id, removed);
  return null;
}

function undoEntry(store, history) {
  const record = historyModule.undoLast(store, history);
  if (record === null) {
    return null;
  }
  return { action: record.action, id: record.id };
}

module.exports = {
  addEntry, normalizeField, updateEntry, deleteEntry, undoEntry,
};
