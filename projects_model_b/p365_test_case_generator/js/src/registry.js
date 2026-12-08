"use strict";

const { cloneRows } = require("./domain");

function createRegistry() {
  const rows = new Map();

  function add(suite) {
    rows.set(suite.sid, suite);
  }

  function get(sid) {
    return rows.get(sid);
  }

  function has(sid) {
    return rows.has(sid);
  }

  function remove(sid) {
    const found = rows.get(sid);
    rows.delete(sid);
    return found;
  }

  function allRows() {
    return Array.from(rows.values());
  }

  function count() {
    return rows.size;
  }

  function totalCases() {
    let total = 0;
    for (const row of rows.values()) total += row.cases;
    return total;
  }

  function snapshot() {
    return cloneRows(Array.from(rows.values()));
  }

  function restore(nextRows) {
    rows.clear();
    for (const row of cloneRows(nextRows)) rows.set(row.sid, row);
  }

  return { add, get, has, remove, allRows, count, totalCases, snapshot, restore };
}

module.exports = { createRegistry };
