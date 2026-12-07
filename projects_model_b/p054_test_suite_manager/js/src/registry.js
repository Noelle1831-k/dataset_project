"use strict";

const domain = require("./domain");

function createRegistry() {
  const cases = new Map();
  const suites = new Map();

  function add(item) {
    if (cases.has(item.id)) {
      return false;
    }
    cases.set(item.id, item);
    if (!suites.has(item.suite)) {
      suites.set(item.suite, new Set());
    }
    suites.get(item.suite).add(item.id);
    return true;
  }

  function get(id) {
    return cases.has(id) ? cases.get(id) : undefined;
  }

  function remove(id) {
    const item = cases.get(id);
    cases.delete(id);
    const bucket = suites.get(item.suite);
    if (bucket !== undefined) {
      bucket.delete(id);
      if (bucket.size === 0) {
        suites.delete(item.suite);
      }
    }
    return item;
  }

  function total() {
    return cases.size;
  }

  function suiteNames() {
    return Array.from(suites.keys()).sort();
  }

  function suiteCases(suite) {
    const bucket = suites.get(suite);
    if (bucket === undefined) {
      return [];
    }
    return Array.from(bucket).sort().map((id) => cases.get(id));
  }

  function allCases() {
    return Array.from(cases.keys()).sort().map((id) => cases.get(id));
  }

  function snapshot() {
    const records = new Map();
    for (const [id, item] of cases) {
      records.set(id, domain.caseRecord(item));
    }
    return records;
  }

  function restore(records) {
    cases.clear();
    suites.clear();
    for (const id of Array.from(records.keys()).sort()) {
      add(domain.restoreCase(records.get(id)));
    }
  }

  function statusCounts() {
    const counts = {};
    for (const status of domain.STATUS_WORDS) {
      counts[status] = 0;
    }
    for (const item of cases.values()) {
      counts[item.status] += 1;
    }
    return counts;
  }

  return { add, get, remove, total, suiteNames, suiteCases, allCases, snapshot, restore, statusCounts };
}

module.exports = { createRegistry };
