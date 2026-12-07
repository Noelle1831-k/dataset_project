"use strict";

const { cloneSeries, snapshotPayload } = require("./domain");

function createRegistry() {
  const items = new Map();
  let revision = 0;

  function count() {
    return items.size;
  }

  function contains(ident) {
    return items.has(ident);
  }

  function get(ident) {
    return items.get(ident);
  }

  function add(series) {
    items.set(series.ident, series);
    revision += 1;
  }

  function remove(ident) {
    items.delete(ident);
    revision += 1;
  }

  function commit() {
    revision += 1;
  }

  function allSeries() {
    return Array.from(items.values());
  }

  function ids() {
    return Array.from(items.keys());
  }

  function snapshot() {
    return {
      revision,
      items: snapshotPayload(allSeries()),
    };
  }

  function restore(payload) {
    items.clear();
    for (const item of payload.items) {
      items.set(item.ident, cloneSeries(item));
    }
    revision = payload.revision;
  }

  function getRevision() {
    return revision;
  }

  return {
    count, contains, get, add, remove, commit, allSeries, ids,
    snapshot, restore, getRevision,
  };
}

module.exports = { createRegistry };
