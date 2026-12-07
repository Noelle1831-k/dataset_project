"use strict";

function createRegistry() {
  const records = new Map();

  function add(record) {
    if (records.has(record.id)) return false;
    records.set(record.id, record);
    return true;
  }

  function get(id) {
    return records.get(id);
  }

  function remove(id) {
    if (!records.has(id)) return undefined;
    const record = records.get(id);
    records.delete(id);
    return record;
  }

  function allRecords() {
    return Array.from(records.keys()).sort().map((key) => records.get(key));
  }

  function snapshot() {
    return Array.from(records.values()).map((record) => Object.assign({}, record));
  }

  function restore(saved) {
    records.clear();
    saved.forEach((record) => records.set(record.id, Object.assign({}, record)));
  }

  function statusCounts() {
    const counts = { queued: 0, converted: 0, failed: 0 };
    records.forEach((record) => { counts[record.status] += 1; });
    return counts;
  }

  function kindCounts() {
    const counts = {};
    records.forEach((record) => {
      counts[record.kind] = (counts[record.kind] || 0) + 1;
    });
    return counts;
  }

  return { add, get, remove, count: () => records.size,
    allRecords, snapshot, restore, statusCounts, kindCounts };
}

module.exports = { createRegistry };
