"use strict";

const { BASE_CAPACITY } = require("./domain");

function createRegistry() {
  let items = [];
  let nextId = 1;

  function reset() {
    items = [];
    nextId = 1;
  }

  function add(kind, level) {
    const item = { id: nextId, kind, level: level || 1 };
    nextId += 1;
    items.push(item);
    return item;
  }

  function get(label) {
    if (typeof label !== "string" || label.length < 2 || label[0].toUpperCase() !== "S") {
      return null;
    }
    const digits = label.slice(1);
    if (!/^[0-9]+$/.test(digits)) {
      return null;
    }
    const ident = Number(digits);
    for (let index = 0; index < items.length; index += 1) {
      if (items[index].id === ident) {
        return items[index];
      }
    }
    return null;
  }

  function countKind(kind) {
    let total = 0;
    for (const item of items) {
      if (item.kind === kind) {
        total += 1;
      }
    }
    return total;
  }

  function capacity() {
    let total = BASE_CAPACITY;
    for (const item of items) {
      if (item.kind === "hab") {
        total += 8 * item.level;
      }
    }
    return total;
  }

  function snapshot() {
    return items.map((item) => ({ id: item.id, kind: item.kind, level: item.level }));
  }

  function restore(rows) {
    items = rows.map((row) => ({ id: row.id, kind: row.kind, level: row.level }));
    let highest = 0;
    for (const item of items) {
      if (item.id > highest) {
        highest = item.id;
      }
    }
    nextId = highest + 1;
  }

  return { add, get, countKind, capacity, snapshot, restore, reset, items: () => items };
}

module.exports = { createRegistry };
