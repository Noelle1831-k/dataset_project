"use strict";

const { compareRecords, domainError } = require("./domain");

function createRegistry() {
  const items = new Map();

  function has(id) {
    return items.has(id);
  }

  function add(record) {
    if (items.has(record.id)) throw domainError("EXISTS");
    items.set(record.id, record);
  }

  function put(record) {
    items.set(record.id, record);
  }

  function get(id) {
    if (!items.has(id)) throw domainError("NOT_FOUND");
    return items.get(id);
  }

  function discard(id) {
    if (!items.has(id)) throw domainError("NOT_FOUND");
    items.delete(id);
  }

  function count() {
    return items.size;
  }

  function totalSize() {
    let total = 0;
    for (const record of items.values()) total += record.size;
    return total;
  }

  function records() {
    const rows = Array.from(items.values());
    rows.sort(compareRecords);
    return rows;
  }

  return { has, add, put, get, discard, count, totalSize, records };
}

module.exports = { createRegistry };
