"use strict";
// Indexed entity repository with id/name uniqueness helpers.
const domain = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(record) {
    if (items.has(record.fid) || nameUsed(record.name)) {
      return false;
    }
    items.set(record.fid, record);
    return true;
  }

  function get(fid) {
    return items.get(fid) || null;
  }

  function remove(fid) {
    const record = items.get(fid);
    if (!record) {
      return null;
    }
    items.delete(fid);
    return record;
  }

  function restore(record) {
    items.set(record.fid, domain.cloneRecord(record));
  }

  function discard(fid) {
    items.delete(fid);
  }

  function count() {
    return items.size;
  }

  function nameUsed(name, exclude) {
    for (const record of items.values()) {
      if (record.fid !== exclude && record.name === name) {
        return true;
      }
    }
    return false;
  }

  function records() {
    const listed = Array.from(items.values());
    listed.sort((left, right) => {
      if (left.fid < right.fid) return -1;
      if (left.fid > right.fid) return 1;
      return 0;
    });
    return listed;
  }

  function allRecords() {
    return Array.from(items.values());
  }

  return {
    add,
    get,
    remove,
    restore,
    delete: discard,
    count,
    nameUsed,
    records,
    allRecords
  };
}

module.exports = { createRegistry };
