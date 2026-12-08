"use strict";

function createRegistry() {
  const records = new Map();

  function count() {
    return records.size;
  }

  function get(fileId) {
    return records.has(fileId) ? records.get(fileId) : null;
  }

  function add(record) {
    if (!record || records.has(record.fileId)) return false;
    records.set(record.fileId, record);
    return true;
  }

  function update(record) {
    if (!record || !records.has(record.fileId)) return false;
    records.set(record.fileId, record);
    return true;
  }

  function remove(fileId) {
    if (!records.has(fileId)) return null;
    const record = records.get(fileId);
    records.delete(fileId);
    return record;
  }

  function allRecords() {
    return Array.from(records.values());
  }

  function lineTotals() {
    let total = 0;
    let covered = 0;
    records.forEach((record) => {
      total += record.total;
      covered += record.covered;
    });
    return { total, covered };
  }

  function ids() {
    return Array.from(records.keys()).sort();
  }

  return { count, get, add, update, remove, allRecords, lineTotals, ids };
}

module.exports = { createRegistry };
