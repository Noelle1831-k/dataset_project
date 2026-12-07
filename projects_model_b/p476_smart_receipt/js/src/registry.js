"use strict";

function createRegistry() {
  let items = new Map();

  return {
    has(identifier) {
      return items.has(identifier);
    },
    get(identifier) {
      return items.get(identifier);
    },
    add(receipt) {
      items.set(receipt.id, receipt);
      return receipt;
    },
    replace(receipt) {
      items.set(receipt.id, receipt);
      return receipt;
    },
    remove(identifier) {
      const receipt = items.get(identifier);
      if (receipt === undefined) {
        return undefined;
      }
      items.delete(identifier);
      return receipt;
    },
    values() {
      return Array.from(items.values());
    },
    count() {
      return items.size;
    },
    snapshot() {
      return new Map(items);
    },
    restore(state) {
      items = new Map(state);
    },
  };
}

module.exports = { createRegistry };
