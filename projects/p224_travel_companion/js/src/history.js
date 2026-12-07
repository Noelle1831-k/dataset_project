"use strict";

const { ParseError } = require("./parser");

function noteAdd(store, rid) {
  store.record({ kind: "add", id: rid });
}

function noteUpdate(store, rid, field, old) {
  store.record({ kind: "update", id: rid, field: field, old: old });
}

function noteDelete(store, rid, leg) {
  store.record({ kind: "del", id: rid, leg: Object.assign({}, leg) });
}

function applyInverse(store, entry) {
  const kind = entry.kind;
  const rid = entry.id;
  if (kind === "add") {
    store.remove(rid);
    return kind;
  }
  if (kind === "update") {
    const leg = store.routes.get(rid);
    if (leg !== undefined) {
      leg[entry.field] = entry.old;
    }
    return kind;
  }
  store.insert(Object.assign({}, entry.leg));
  return kind;
}

function undoLast(store) {
  const entry = store.lastEntry();
  if (entry === null) {
    throw new ParseError("EMPTY");
  }
  store.dropEntry();
  const kind = applyInverse(store, entry);
  return ["OK UNDO " + kind + " " + entry.id + " " + store.count()];
}

function depth(store) {
  return store.history.length;
}

module.exports = { noteAdd, noteUpdate, noteDelete, applyInverse, undoLast, depth };
