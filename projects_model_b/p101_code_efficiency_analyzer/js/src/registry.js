"use strict";

const { cloneRecord } = require("./domain");

function createRegistry() {
  const items = new Map();
  let seq = 0;
  let mutations = 0;

  function nextSeq() {
    seq += 1;
    return seq;
  }

  function contains(rid) {
    return items.has(rid);
  }

  function add(record) {
    if (items.has(record.rid)) return false;
    items.set(record.rid, record);
    if (record.seq > seq) seq = record.seq;
    return true;
  }

  function replace(record) {
    if (record === null || !items.has(record.rid)) return false;
    items.set(record.rid, record);
    return true;
  }

  function get(rid) {
    const found = items.get(rid);
    return found === undefined ? null : found;
  }

  function remove(rid) {
    const found = items.get(rid);
    if (found === undefined) return null;
    items.delete(rid);
    return found;
  }

  function records() {
    const list = Array.from(items.values());
    list.sort((left, right) => left.seq - right.seq);
    return list;
  }

  function ids() {
    return Array.from(items.keys()).sort((left, right) => left - right);
  }

  function snapshot() {
    return records().map(cloneRecord);
  }

  function bump() {
    mutations += 1;
    return mutations;
  }

  function stats() {
    return { size: items.size, mutations };
  }

  return { nextSeq, contains, add, replace, get, remove, records, ids, snapshot, bump, stats };
}

module.exports = { createRegistry };
