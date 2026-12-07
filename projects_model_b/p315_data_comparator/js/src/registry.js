"use strict";

const { createDataset, rowCount } = require("./domain");

function createRegistry() {
  const items = Object.create(null);
  let created = 0;

  function contains(ident) {
    return Object.prototype.hasOwnProperty.call(items, ident);
  }

  function add(ident, ncols) {
    const dataset = createDataset(ident, ncols);
    items[ident] = dataset;
    created += 1;
    return dataset;
  }

  function get(ident) {
    return contains(ident) ? items[ident] : undefined;
  }

  function drop(ident) {
    if (!contains(ident)) return undefined;
    const dataset = items[ident];
    delete items[ident];
    created -= 1;
    return dataset;
  }

  function totalRows() {
    let total = 0;
    for (const ident of Object.keys(items)) {
      total += rowCount(items[ident]);
    }
    return total;
  }

  return { items, contains, add, get, drop, totalRows };
}

module.exports = { createRegistry };
