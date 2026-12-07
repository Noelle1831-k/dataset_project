"use strict";

const domain = require("./domain");
const LIMIT = 300;

function createRegistry() {
  const items = {};
  return {
    size() { return Object.keys(items).length; },
    get(id) { return items[id]; },
    contains(id) { return Object.prototype.hasOwnProperty.call(items, id); },
    add(expr) {
      if (this.contains(expr.id) || this.size() >= LIMIT) return false;
      items[expr.id] = expr;
      return true;
    },
    replace(expr) {
      if (!this.contains(expr.id)) return false;
      items[expr.id] = expr;
      return true;
    },
    remove(id) {
      if (!this.contains(id)) return undefined;
      const value = items[id];
      delete items[id];
      return value;
    },
    snapshot() { return Object.keys(items).map((id) => domain.cloneExpression(items[id])); },
    restore(frame) {
      for (const id of Object.keys(items)) delete items[id];
      for (const expr of frame) items[expr.id] = domain.cloneExpression(expr);
    },
    ordered() {
      return Object.keys(items).sort().map((id) => items[id]);
    },
  };
}

module.exports = { LIMIT, createRegistry };
