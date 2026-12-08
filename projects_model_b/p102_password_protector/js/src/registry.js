"use strict";

const { makeError } = require("./lexer");

function createRegistry() {
  const rows = new Map();

  function getAny(ident) {
    return rows.get(ident);
  }

  function getActive(ident) {
    const row = rows.get(ident);
    if (row === undefined || !row.active) throw makeError("NOT_FOUND");
    return row;
  }

  function hasActive(ident) {
    const row = rows.get(ident);
    return row !== undefined && row.active;
  }

  function put(record) {
    rows.set(record.ident, record);
  }

  function erase(ident) {
    rows.delete(ident);
  }

  function activeRows() {
    const selected = [];
    for (const row of rows.values()) {
      if (row.active) selected.push(row);
    }
    selected.sort((left, right) => {
      if (left.ident < right.ident) return -1;
      if (left.ident > right.ident) return 1;
      return 0;
    });
    return selected;
  }

  function activeCount() {
    let count = 0;
    for (const row of rows.values()) {
      if (row.active) count += 1;
    }
    return count;
  }

  function serviceCount() {
    const names = new Set();
    for (const row of rows.values()) {
      if (row.active) names.add(row.service);
    }
    return names.size;
  }

  return { getAny, getActive, hasActive, put, erase, activeRows, activeCount, serviceCount };
}

module.exports = { createRegistry };
