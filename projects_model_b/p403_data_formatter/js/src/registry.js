"use strict";

const { ProtocolError } = require("./lexer");
const { ST_ARG, ST_NOT_FOUND } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(dataset) {
    if (items.has(dataset.id)) throw new ProtocolError(ST_ARG);
    items.set(dataset.id, dataset);
    return dataset;
  }

  function get(ident) {
    const dataset = items.get(ident);
    if (dataset === undefined) throw new ProtocolError(ST_NOT_FOUND);
    return dataset;
  }

  function values() {
    return Array.from(items.values());
  }

  function size() {
    return items.size;
  }

  function totalRows() {
    return values().reduce((total, dataset) => total + dataset.rows.length, 0);
  }

  return { add, get, values, size, totalRows };
}

module.exports = { createRegistry };
