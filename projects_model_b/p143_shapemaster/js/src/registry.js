"use strict";
// Dictionary-backed shape repository exposed as a module closure.
const { LexError } = require("./lexer");

function compareId(a, b) {
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

function createRegistry() {
  let items = Object.create(null);
  let totalDefined = 0;
  let totalRemoved = 0;

  function count() {
    return Object.keys(items).length;
  }

  function get(ident) {
    return Object.prototype.hasOwnProperty.call(items, ident) ? items[ident] : null;
  }

  function add(shape) {
    if (Object.prototype.hasOwnProperty.call(items, shape.id)) throw new LexError("DUP_ID");
    items[shape.id] = shape;
    totalDefined += 1;
  }

  function replace(shape) {
    if (!Object.prototype.hasOwnProperty.call(items, shape.id)) throw new LexError("NOT_FOUND");
    items[shape.id] = shape;
  }

  function remove(ident) {
    const shape = get(ident);
    if (shape === null) throw new LexError("NOT_FOUND");
    delete items[ident];
    totalRemoved += 1;
    return shape;
  }

  function shapes() {
    return Object.keys(items).sort(compareId).map((key) => items[key]);
  }

  function snapshot() {
    return shapes().map((shape) => shape.clone());
  }

  function restore(snapshot) {
    items = Object.create(null);
    for (const shape of snapshot) items[shape.id] = shape.clone();
  }

  function layerMax() {
    const current = shapes();
    if (current.length === 0) return 0;
    return current.reduce((best, shape) => Math.max(best, shape.layer), 0);
  }

  function stats() {
    return { present: count(), totalDefined, totalRemoved };
  }

  return { count, get, add, replace, remove, shapes, snapshot, restore, layerMax, stats };
}

module.exports = { createRegistry };
