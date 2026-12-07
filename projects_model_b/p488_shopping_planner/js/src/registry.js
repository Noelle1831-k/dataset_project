"use strict";

const { ProtocolError } = require("./lexer");
const { buildItem, updateItem, requireId, spendOf, valueOf, efficiencyOf } =
  require("./domain");

function createRegistry() {
  const rows = new Map();
  return {
    has(id) {
      return rows.has(id);
    },
    add(item) {
      if (rows.has(item.id)) {
        throw new ProtocolError("DUP");
      }
      rows.set(item.id, item);
    },
    get(id) {
      const item = rows.get(id);
      if (item === undefined) {
        throw new ProtocolError("NOT_FOUND");
      }
      return item;
    },
    put(item) {
      if (!rows.has(item.id)) {
        throw new ProtocolError("NOT_FOUND");
      }
      rows.set(item.id, item);
    },
    remove(id) {
      if (!rows.has(id)) {
        throw new ProtocolError("NOT_FOUND");
      }
      rows.delete(id);
    },
    size() {
      return rows.size;
    },
    snapshot() {
      return new Map(rows);
    },
    restore(snapshot) {
      rows.clear();
      for (const [key, item] of snapshot.entries()) {
        rows.set(key, item);
      }
    },
    list() {
      return Array.from(rows.values()).sort((left, right) =>
        left.id < right.id ? -1 : left.id > right.id ? 1 : 0
      );
    },
    counters() {
      let qty = 0;
      let spend = 0;
      let value = 0;
      for (const item of rows.values()) {
        qty += item.qty;
        spend += spendOf(item);
        value += valueOf(item);
      }
      return { qty, spend, value };
    },
  };
}

function describe(item) {
  return {
    ...item,
    spend: spendOf(item),
    value: valueOf(item),
    efficiency: efficiencyOf(item),
  };
}

module.exports = { createRegistry, describe };
