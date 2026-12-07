"use strict";

function matches(entry, lang, kind) {
  if (lang !== "*" && entry.lang !== lang) {
    return false;
  }
  if (kind !== "*" && entry.kind !== kind) {
    return false;
  }
  return true;
}

function filterEntries(store, lang, kind) {
  const result = [];
  for (const entry of store.allEntries()) {
    if (matches(entry, lang, kind)) {
      result.push(entry);
    }
  }
  return result;
}

function listIds(store, lang, kind) {
  const ids = [];
  for (const entry of filterEntries(store, lang, kind)) {
    ids.push(entry.id);
  }
  return ids;
}

function countMatches(entries) {
  const seen = {};
  for (const entry of entries) {
    const key = entry.lang + ":" + entry.kind;
    seen[key] = (seen[key] || 0) + 1;
  }
  return seen;
}

module.exports = { matches, filterEntries, listIds, countMatches };
