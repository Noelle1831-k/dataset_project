"use strict";

const { STATUSES, compareIds } = require("./domain");

function createRegistry() {
  const records = new Map();

  function size() {
    return records.size;
  }

  function get(recordId) {
    return records.get(recordId);
  }

  function add(record) {
    if (records.has(record.id)) {
      return false;
    }
    records.set(record.id, record);
    return true;
  }

  function put(record) {
    records.set(record.id, record);
  }

  function discard(recordId) {
    return records.delete(recordId);
  }

  function values() {
    return Array.from(records.values()).sort((left, right) => compareIds(left.id, right.id));
  }

  function statusCounts() {
    const counts = { OPEN: 0, INVESTIGATING: 0, MITIGATED: 0, CLOSED: 0 };
    for (const record of records.values()) {
      counts[record.status] += 1;
    }
    return counts;
  }

  return { size, get, add, put, discard, values, statusCounts };
}

module.exports = { createRegistry };
