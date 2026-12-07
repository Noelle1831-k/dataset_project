"use strict";

// Indexed repository factory with lifetime mutation counters.
function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const records = new Map();
  let registrations = 0;
  let removals = 0;

  function get(recordId) {
    return records.get(recordId);
  }

  function has(recordId) {
    return records.has(recordId);
  }

  function put(record) {
    if (!records.has(record.id)) {
      registrations += 1;
    }
    records.set(record.id, record);
  }

  function remove(recordId) {
    if (!records.has(recordId)) {
      return false;
    }
    records.delete(recordId);
    removals += 1;
    return true;
  }

  function count() {
    return records.size;
  }

  function all() {
    return Array.from(records.values());
  }

  function ordered() {
    return all().sort((left, right) => (left.date - right.date) || compareId(left.id, right.id));
  }

  function stats() {
    return { active: records.size, registrations, removals };
  }

  return { get, has, put, remove, count, all, ordered, stats };
}

module.exports = { createRegistry, compareId };
