"use strict";

const { cloneVerb } = require("./domain");

function createRegistry() {
  const records = {};
  let counter = 0;

  function add(verb) {
    if (Object.prototype.hasOwnProperty.call(records, verb.ident)) return false;
    counter += 1;
    verb.seq = counter;
    records[verb.ident] = verb;
    return true;
  }

  function get(ident) {
    return Object.prototype.hasOwnProperty.call(records, ident) ? records[ident] : undefined;
  }

  function remove(ident) {
    if (!Object.prototype.hasOwnProperty.call(records, ident)) return false;
    delete records[ident];
    return true;
  }

  function recordsList() {
    return Object.keys(records).sort().map((key) => records[key]);
  }

  function count() {
    return Object.keys(records).length;
  }

  function snapshot() {
    const copied = {};
    for (const key of Object.keys(records)) copied[key] = cloneVerb(records[key]);
    return { counter, records: copied };
  }

  function restore(snap) {
    counter = snap.counter;
    for (const key of Object.keys(records)) delete records[key];
    for (const key of Object.keys(snap.records)) records[key] = cloneVerb(snap.records[key]);
  }

  return { add, get, remove, recordsList, count, snapshot, restore, values: () => Object.values(records) };
}

module.exports = { createRegistry };
