"use strict";

const { cloneItem } = require("./domain");
const { protocolError } = require("./lexer");

const CREATE = "CREATE";
const UPDATE = "UPDATE";
const REMOVE = "REMOVE";

function createJournal(limit) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function pushEntry(kind, snapshot, id) {
    entries.push({ kind, snapshot, id });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function recordCreate(item) {
    pushEntry(CREATE, cloneItem(item), item.id);
  }

  function recordUpdate(id, before) {
    pushEntry(UPDATE, cloneItem(before), id);
  }

  function recordRemove(item) {
    pushEntry(REMOVE, cloneItem(item), item.id);
  }

  function revert(registry, count) {
    if (count < 1 || count > entries.length) {
      throw protocolError("NO_HISTORY");
    }
    let applied = 0;
    while (applied < count) {
      const entry = entries.pop();
      if (entry.kind === CREATE) {
        registry.remove(entry.snapshot.id);
      } else {
        registry.insert(cloneItem(entry.snapshot));
      }
      applied += 1;
    }
    return applied;
  }

  function peekKind() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1].kind;
  }

  return { depth, recordCreate, recordUpdate, recordRemove, revert, peekKind };
}

module.exports = { CREATE, UPDATE, REMOVE, createJournal };
