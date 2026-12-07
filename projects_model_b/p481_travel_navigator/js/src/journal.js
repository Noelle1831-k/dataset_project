"use strict";

const { cloneRoute } = require("./domain.js");

const OP_ADD = "ADD";
const OP_UPDATE = "UPDATE";
const OP_REMOVE = "REMOVE";

function createJournal() {
  const entries = [];

  function recordAdd(route) {
    entries.push({ op: OP_ADD, route: cloneRoute(route) });
  }

  function recordUpdate(route) {
    entries.push({ op: OP_UPDATE, route: cloneRoute(route) });
  }

  function recordRemove(id) {
    entries.push({ op: OP_REMOVE, id });
  }

  function version() {
    return entries.length;
  }

  function restore(registry, target) {
    if (target < 0 || target > entries.length) {
      return "ERR VERSION";
    }
    const rebuilt = new Map();
    for (let index = 0; index < target; index += 1) {
      const entry = entries[index];
      if (entry.op === OP_REMOVE) {
        rebuilt.delete(entry.id);
      } else {
        rebuilt.set(entry.route.id, cloneRoute(entry.route));
      }
    }
    registry.replaceAll(rebuilt);
    entries.length = target;
    return null;
  }

  function lastOperation() {
    return entries.length ? entries[entries.length - 1].op : "EMPTY";
  }

  return { recordAdd, recordUpdate, recordRemove, version, restore, lastOperation };
}

module.exports = { createJournal, OP_ADD, OP_UPDATE, OP_REMOVE };
