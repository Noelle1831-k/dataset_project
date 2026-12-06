"use strict";

const MAX_ENTRIES = 1000;

function newStore() {
  return { items: new Map(), order: 0 };
}

function makeEntry(id, title, region, kind, quality, popularity, visits) {
  return { id, title, region, kind, quality, popularity, visits };
}

function copyEntry(entry) {
  if (entry === null || entry === undefined) {
    return null;
  }
  return {
    id: entry.id,
    title: entry.title,
    region: entry.region,
    kind: entry.kind,
    quality: entry.quality,
    popularity: entry.popularity,
    visits: entry.visits,
  };
}

function storeGet(store, id) {
  const entry = store.items.get(id);
  return entry === undefined ? null : entry;
}

function storeExists(store, id) {
  return store.items.has(id);
}

function storeCount(store) {
  return store.items.size;
}

function storeFull(store) {
  return store.items.size >= MAX_ENTRIES;
}

function storeInsert(store, entry) {
  if (storeFull(store)) {
    return false;
  }
  store.items.set(entry.id, copyEntry(entry));
  store.order += 1;
  return true;
}

function storeRemove(store, id) {
  if (!store.items.has(id)) {
    return null;
  }
  const removed = store.items.get(id);
  store.items.delete(id);
  store.order += 1;
  return removed;
}

function allEntries(store) {
  const keys = Array.from(store.items.keys()).sort();
  const result = [];
  for (const key of keys) {
    result.push(store.items.get(key));
  }
  return result;
}

function distinctRegions(entries) {
  const seen = new Set();
  for (const entry of entries) {
    seen.add(entry.region);
  }
  return seen.size;
}

module.exports = {
  MAX_ENTRIES, newStore, makeEntry, copyEntry, storeGet, storeExists,
  storeCount, storeFull, storeInsert, storeRemove, allEntries,
  distinctRegions,
};
