"use strict";

const { decodeInt } = require("./lexer");
const { buildBook, updateBook } = require("./domain");

function createOperationEngine(registry, journal) {
  function register(pairs) {
    const built = buildBook(pairs);
    if (!built.ok) {
      return { ok: false, error: built.error };
    }
    if (registry.contains(built.book.id)) {
      return { ok: false, error: "DUPLICATE" };
    }
    journal.record(registry);
    registry.add(built.book);
    return { ok: true, lines: [`OK REGISTER ${built.book.id} ${registry.size()}`] };
  }

  function update(pairs) {
    const decoded = decodeInt(pairs.id === undefined ? "" : pairs.id,
                              1, 1000000);
    if (!decoded.ok) {
      return { ok: false, error: decoded.error };
    }
    const book = registry.get(decoded.value);
    if (book === null) {
      return { ok: false, error: "NOT_FOUND" };
    }
    const changed = updateBook(book, pairs);
    if (!changed.ok) {
      return { ok: false, error: changed.error };
    }
    journal.record(registry);
    registry.replace(changed.book);
    return { ok: true, lines: [`OK UPDATE ${decoded.value} ${registry.size()}`] };
  }

  function remove(pairs) {
    const keys = Object.keys(pairs);
    if (keys.length !== 1 || !Object.prototype.hasOwnProperty.call(pairs, "id")) {
      return { ok: false, error: "BAD_ARG" };
    }
    const decoded = decodeInt(pairs.id, 1, 1000000);
    if (!decoded.ok) {
      return { ok: false, error: decoded.error };
    }
    if (!registry.contains(decoded.value)) {
      return { ok: false, error: "NOT_FOUND" };
    }
    journal.record(registry);
    registry.remove(decoded.value);
    return { ok: true, lines: [`OK REMOVE ${decoded.value} ${registry.size()}`] };
  }

  function rollback(pairs) {
    const keys = Object.keys(pairs);
    if (keys.length !== 1 || !Object.prototype.hasOwnProperty.call(pairs, "steps")) {
      return { ok: false, error: "BAD_ARG" };
    }
    const decoded = decodeInt(pairs.steps, 1, 2048);
    if (!decoded.ok) {
      return { ok: false, error: decoded.error };
    }
    if (decoded.value > journal.depth()) {
      return { ok: false, error: "RANGE" };
    }
    journal.rollback(registry, decoded.value);
    return { ok: true, lines: [
      `OK ROLLBACK ${decoded.value} ${journal.depth()} ${registry.size()}`,
    ] };
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
