"use strict";

const { ProtocolError } = require("./lexer");
const { cloneRecord } = require("./domain");

function createRegistry() {
  const store = Object.create(null);

  return {
    add(record) {
      if (Object.prototype.hasOwnProperty.call(store, record.id)) {
        throw new ProtocolError("DUPLICATE");
      }
      store[record.id] = record;
    },
    get(id) {
      return Object.prototype.hasOwnProperty.call(store, id) ? store[id] : undefined;
    },
    remove(id) {
      if (!Object.prototype.hasOwnProperty.call(store, id)) {
        return undefined;
      }
      const record = store[id];
      delete store[id];
      return record;
    },
    count() {
      return Object.keys(store).length;
    },
    list() {
      return Object.keys(store).sort().map((key) => cloneRecord(store[key]));
    },
    totalUses() {
      let total = 0;
      for (const key of Object.keys(store)) {
        total += store[key].uses;
      }
      return total;
    },
    snapshot() {
      const state = Object.create(null);
      for (const key of Object.keys(store)) {
        state[key] = cloneRecord(store[key]);
      }
      return state;
    },
    restore(snapshot) {
      for (const key of Object.keys(store)) {
        delete store[key];
      }
      for (const key of Object.keys(snapshot)) {
        store[key] = cloneRecord(snapshot[key]);
      }
    },
  };
}

module.exports = { createRegistry };
