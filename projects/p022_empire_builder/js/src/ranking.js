"use strict";

const store = require("./store");

function collect(emp) {
  const rows = [];
  for (const key of store.BUILDING_ORDER) {
    if (emp.buildings[key] > 0) {
      rows.push([key, emp.buildings[key]]);
    }
  }
  for (const key of store.UNIT_ORDER) {
    if (emp.units[key] > 0) {
      rows.push([key, emp.units[key]]);
    }
  }
  return rows;
}

function before(a, b) {
  if (a[1] !== b[1]) {
    return a[1] > b[1];
  }
  return a[0] < b[0];
}

function sortRows(rows) {
  let i = 1;
  while (i < rows.length) {
    let j = i;
    while (j > 0 && before(rows[j], rows[j - 1])) {
      const hold = rows[j];
      rows[j] = rows[j - 1];
      rows[j - 1] = hold;
      j -= 1;
    }
    i += 1;
  }
  return rows;
}

function topK(emp, k) {
  const rows = sortRows(collect(emp));
  if (k < rows.length) {
    return rows.slice(0, k);
  }
  return rows;
}

function strongest(emp) {
  const rows = collect(emp);
  if (rows.length === 0) {
    return null;
  }
  let best = rows[0];
  for (let i = 1; i < rows.length; i += 1) {
    if (before(rows[i], best)) {
      best = rows[i];
    }
  }
  return best;
}

module.exports = { collect, before, sortRows, topK, strongest };
