"use strict";

const { MAX_FILES, parseAdd, parseSet, tokenOk } = require("./parser");
const { makeEntry, validEntry, copyEntry } = require("./store");

function applyAdd(store, parts) {
  const [err, data] = parseAdd(parts);
  if (err) {
    return err;
  }
  if (store.has(data.id)) {
    return "DUP_ID";
  }
  if (store.size() >= MAX_FILES) {
    return "CAP";
  }
  const entry = makeEntry(
    data.id, data.lang, data.kind,
    data.loc, data.blank, data.comment, data.cplx
  );
  store.put(entry);
  return null;
}

function applySet(store, parts) {
  const [err, parsed] = parseSet(parts);
  if (err) {
    return err;
  }
  const [fid, field, value] = parsed;
  const entry = store.get(fid);
  if (entry === undefined) {
    return "NO_ID";
  }
  const updated = copyEntry(entry);
  updated[field] = value;
  if (!validEntry(updated)) {
    return "RANGE";
  }
  store.put(updated);
  return null;
}

function applyDel(store, parts) {
  if (parts.length !== 2) {
    return "ARGS";
  }
  const fid = parts[1];
  if (!tokenOk(fid)) {
    return "ID";
  }
  if (!store.remove(fid)) {
    return "NO_ID";
  }
  return null;
}

module.exports = { applyAdd, applySet, applyDel };
