"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  const order = [];

  function add(record) {
    items.set(record.file_id, record);
    order.push(record.file_id);
  }

  function get(fileId) {
    return items.get(fileId);
  }

  function remove(fileId) {
    if (!items.has(fileId)) return false;
    items.delete(fileId);
    const index = order.indexOf(fileId);
    if (index >= 0) order.splice(index, 1);
    return true;
  }

  function records() {
    return order.map((fileId) => items.get(fileId));
  }

  function count() {
    return items.size;
  }

  function audited() {
    return records().filter((record) => record.audits > 0);
  }

  function capture() {
    return { order: order.slice(), items: records().map(domain.cloneRecord) };
  }

  function restore(state) {
    items.clear();
    order.length = 0;
    for (const record of state.items) {
      const copy = domain.cloneRecord(record);
      items.set(copy.file_id, copy);
      order.push(copy.file_id);
    }
  }

  return { add, get, remove, records, count, audited, capture, restore };
}

module.exports = { createRegistry };
