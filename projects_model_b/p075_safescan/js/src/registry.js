"use strict";

const { MAX_FILES, cloneRecord, baseStatus } = require("./domain");

function createRegistry() {
  const records = new Map();

  function size() {
    return records.size;
  }

  function has(rid) {
    return records.has(rid);
  }

  function get(rid) {
    return records.get(rid);
  }

  function insert(record) {
    if (records.has(record.id)) return false;
    if (records.size >= MAX_FILES) return false;
    records.set(record.id, record);
    return true;
  }

  function remove(rid) {
    const record = records.get(rid);
    if (record === undefined) return null;
    records.delete(rid);
    return record;
  }

  function all() {
    return Array.from(records.values());
  }

  function snapshot() {
    return all().map(cloneRecord);
  }

  function restore(snap) {
    records.clear();
    for (const record of snap) {
      records.set(record.id, cloneRecord(record));
    }
  }

  function counts() {
    const tally = { clean: 0, suspect: 0, infected: 0, quarantined: 0 };
    for (const record of records.values()) {
      if (record.quarantine) tally.quarantined += 1;
      const band = baseStatus(record.risk);
      if (band === "CLEAN") tally.clean += 1;
      else if (band === "SUSPECT") tally.suspect += 1;
      else tally.infected += 1;
    }
    return tally;
  }

  return { size, has, get, insert, remove, all, snapshot, restore, counts };
}

module.exports = { createRegistry };
