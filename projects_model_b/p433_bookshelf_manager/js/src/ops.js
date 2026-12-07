"use strict";

const { buildBook, buildUpdate } = require("./domain");

function createOperationEngine(registry, journal) {
  let mutations = 0;

  function register(fields) {
    const built = buildBook(fields);
    if (built.error) return built.error;
    if (registry.contains(built.book.bookId)) return "ERR DUP_ID";
    journal.record(built.book.bookId, null);
    registry.add(built.book);
    mutations += 1;
    return "OK REGISTERED " + built.book.bookId;
  }

  function update(fields) {
    if (!Object.prototype.hasOwnProperty.call(fields, "id") || fields.id.length === 0) {
      return "ERR ARG";
    }
    const current = registry.get(fields.id);
    if (current === null) return "ERR NOT_FOUND";
    const changed = buildUpdate(current, fields);
    if (changed.error) return changed.error;
    journal.record(fields.id, current);
    registry.restore(fields.id, changed.book);
    mutations += 1;
    return "OK UPDATED " + fields.id;
  }

  function remove(fields) {
    if (!Object.prototype.hasOwnProperty.call(fields, "id") || fields.id.length === 0) {
      return "ERR ARG";
    }
    const current = registry.get(fields.id);
    if (current === null) return "ERR NOT_FOUND";
    journal.record(fields.id, current);
    registry.remove(fields.id);
    mutations += 1;
    return "OK REMOVED " + fields.id;
  }

  function restore(bookId, previous) {
    registry.restore(bookId, previous);
    return "OK";
  }

  function counters() {
    return {
      books: registry.count(),
      shelves: Object.keys(registry.shelfCounts()).length,
      mutations,
      history: journal.depth(),
    };
  }

  return { register, update, remove, restore, counters };
}

module.exports = { createOperationEngine };
