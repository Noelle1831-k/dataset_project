"use strict";

const { KINDS, VERDICTS, cloneRecord, isAlert, invalid } = require("./domain");

const MAX_RECORDS = 1000;

function createRegistry() {
  const records = new Map();
  let kindCounts = countsFor(KINDS);
  let verdictCounts = countsFor(VERDICTS);
  let alerts = 0;

  function countsFor(keys) {
    const result = {};
    for (const key of keys) result[key] = 0;
    return result;
  }

  function adjust(record, delta) {
    kindCounts[record.kind] += delta;
    verdictCounts[record.verdict] += delta;
    alerts += isAlert(record) ? delta : 0;
  }

  function get(id) {
    return records.get(id);
  }

  function contains(id) {
    return records.has(id);
  }

  function size() {
    return records.size;
  }

  function insert(record) {
    if (records.has(record.id)) throw invalid("DUPLICATE");
    if (records.size >= MAX_RECORDS) throw invalid("CAPACITY");
    records.set(record.id, record);
    adjust(record, 1);
  }

  function replace(record) {
    const old = records.get(record.id);
    adjust(old, -1);
    records.set(record.id, record);
    adjust(record, 1);
  }

  function remove(id) {
    if (!records.has(id)) return undefined;
    const old = records.get(id);
    records.delete(id);
    adjust(old, -1);
    return old;
  }

  function ordered() {
    return Array.from(records.keys()).sort().map((key) => records.get(key));
  }

  function snapshot() {
    return ordered().map(cloneRecord);
  }

  function restore(detached) {
    records.clear();
    kindCounts = countsFor(KINDS);
    verdictCounts = countsFor(VERDICTS);
    alerts = 0;
    for (const record of detached) {
      const saved = cloneRecord(record);
      records.set(saved.id, saved);
      adjust(saved, 1);
    }
  }

  return {
    get, contains, size, insert, replace, remove, ordered, snapshot, restore,
    getAlerts: () => alerts,
    getKindCounts: () => kindCounts,
    getVerdictCounts: () => verdictCounts,
  };
}

module.exports = { createRegistry, MAX_RECORDS };
