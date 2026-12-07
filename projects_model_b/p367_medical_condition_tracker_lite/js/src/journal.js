"use strict";

const { cloneCondition } = require("./domain");

const MAX_JOURNAL = 900;

function createJournal() {
  const entries = [];
  return {
    count() {
      return entries.length;
    },
    hasCapacity() {
      return entries.length < MAX_JOURNAL;
    },
    record(operation, id, before) {
      if (entries.length >= MAX_JOURNAL) {
        return false;
      }
      entries.push({
        operation,
        id,
        before: before === null || before === undefined ? null : cloneCondition(before),
      });
      return true;
    },
    rewind(registry, steps) {
      if (steps <= 0) {
        return "ERR ARG";
      }
      if (steps > entries.length) {
        return "ERR EMPTY";
      }
      for (let index = 0; index < steps; index += 1) {
        const entry = entries.pop();
        if (entry.before === null) {
          registry.remove(entry.id);
        } else {
          registry.replace(cloneCondition(entry.before));
        }
      }
      return null;
    },
  };
}

module.exports = { MAX_JOURNAL, createJournal };
