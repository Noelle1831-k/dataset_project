"use strict";

const { STATUS_ACTIVE, STATUS_ARCHIVED } = require("./domain");

function createRegistry() {
  const byId = new Map();
  const byName = new Map();
  let issued = 0;

  function allocate() {
    issued += 1;
    return issued;
  }

  function get(rid) {
    return byId.has(rid) ? byId.get(rid) : null;
  }

  function find(name) {
    if (!byName.has(name)) return null;
    return get(byName.get(name));
  }

  function insert(record) {
    byId.set(record.rid, record);
    byName.set(record.name, record.rid);
    if (record.rid > issued) issued = record.rid;
    return record;
  }

  function drop(rid) {
    if (!byId.has(rid)) return null;
    const record = byId.get(rid);
    byId.delete(rid);
    if (byName.get(record.name) === rid) byName.delete(record.name);
    return record;
  }

  function rename(record, newName) {
    if (byName.get(record.name) === record.rid) byName.delete(record.name);
    record.name = newName;
    byName.set(newName, record.rid);
    return record;
  }

  function records() {
    const ids = Array.from(byId.keys()).sort((left, right) => left - right);
    return ids.map((rid) => byId.get(rid));
  }

  function active() {
    return records().filter((record) => record.status === STATUS_ACTIVE);
  }

  function count(status) {
    if (status === undefined) return byId.size;
    let total = 0;
    byId.forEach((record) => {
      if (record.status === status) total += 1;
    });
    return total;
  }

  function totals() {
    return [count(STATUS_ACTIVE), count(STATUS_ARCHIVED), issued];
  }

  return { allocate, get, find, insert, drop, rename, records, active, count, totals };
}

module.exports = { createRegistry };
