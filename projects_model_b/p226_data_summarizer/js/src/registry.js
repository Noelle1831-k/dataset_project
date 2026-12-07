"use strict";
const { ProtocolError } = require("./lexer");
const MAX_RECORDS = 300;

function createRegistry() {
  const records = new Map();
  let revision = 0;

  function get(id) {
    return records.get(id);
  }

  function add(record) {
    if (records.size >= MAX_RECORDS) throw new ProtocolError("CAPACITY");
    records.set(record.id, record);
    revision += 1;
  }

  function update(record) {
    records.set(record.id, record);
    revision += 1;
  }

  function remove(id) {
    records.delete(id);
    revision += 1;
  }

  function ordered() {
    return Array.from(records.values()).sort((left, right) => left.id - right.id);
  }

  function snapshot() {
    return { records: new Map(records), revision };
  }

  function restore(state) {
    records.clear();
    for (const [id, record] of state.records) records.set(id, record);
    revision = state.revision;
  }

  return { get, add, update, remove, ordered, snapshot, restore, revision: () => revision };
}

module.exports = { MAX_RECORDS, createRegistry };
